#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <conio.h>

#define MAX_TURNS 20
#define MAX_LOOPS 3

void clearConsole()
{
    HANDLE console=GetStdHandle(STD_OUTPUT_HANDLE);
    COORD position={0,0};
    DWORD written;
    CONSOLE_SCREEN_BUFFER_INFO info;

    GetConsoleScreenBufferInfo(console,&info);
    FillConsoleOutputCharacterA(console,' ',info.dwSize.X*info.dwSize.Y,position,&written);
    SetConsoleCursorPosition(console,position);
}

void checkPuzzle(int row,int column,int *switch1,int *switch2,int *door,int *puzzle)
{
    if(row==1 && column==7)
        *switch1=1;

    if(row==3 && column==6)
        *switch2=1;

    if(*switch1==1 && *switch2==1)
    {
        *door=1;
        *puzzle=1;
    }
}

int validGhostMove(int row,int column,char map[8][10],int door)
{
    if(row<0 || row>=8 || column<0 || column>=9)
        return 0;

    if(map[row][column]=='#')
        return 0;

    if(map[row][column]=='D' && door==0)
        return 0;

    return 1;
}

int moveGhost(int *ghostrow,int *ghostcolumn,int playerrow,int playercolumn,char map[8][10],int door)
{
    int row=*ghostrow;
    int column=*ghostcolumn;

    int rowDistance=playerrow-row;
    int columnDistance=playercolumn-column;

    int nextrow=row;
    int nextcolumn=column;

    if(abs(rowDistance)>=abs(columnDistance))
    {
        if(rowDistance>0 && validGhostMove(row+1,column,map,door))
            nextrow=row+1;
        else if(rowDistance<0 && validGhostMove(row-1,column,map,door))
            nextrow=row-1;
        else if(columnDistance>0 && validGhostMove(row,column+1,map,door))
            nextcolumn=column+1;
        else if(columnDistance<0 && validGhostMove(row,column-1,map,door))
            nextcolumn=column-1;
    }
    else
    {
        if(columnDistance>0 && validGhostMove(row,column+1,map,door))
            nextcolumn=column+1;
        else if(columnDistance<0 && validGhostMove(row,column-1,map,door))
            nextcolumn=column-1;
        else if(rowDistance>0 && validGhostMove(row+1,column,map,door))
            nextrow=row+1;
        else if(rowDistance<0 && validGhostMove(row-1,column,map,door))
            nextrow=row-1;
    }

    if(nextrow==row && nextcolumn==column)
    {
        int bestDistance=abs(playerrow-row)+abs(playercolumn-column);

        int directions[4][2]={
            {-1,0},
            {1,0},
            {0,-1},
            {0,1}
        };

        for(int i=0;i<4;i++)
        {
            int r=row+directions[i][0];
            int c=column+directions[i][1];

            if(validGhostMove(r,c,map,door))
            {
                int distance=abs(playerrow-r)+abs(playercolumn-c);

                if(distance<bestDistance)
                {
                    bestDistance=distance;
                    nextrow=r;
                    nextcolumn=c;
                }
            }
        }
    }

    *ghostrow=nextrow;
    *ghostcolumn=nextcolumn;

    return (*ghostrow==playerrow && *ghostcolumn==playercolumn);
}

void resetLoop(int *loop,int *playerrow,int *playercolumn,int *ghostrow,int *ghostcolumn,int *turnsLeft,int *switch1,int *switch2,int *door,int *puzzle)
{
    (*loop)++;

    *playerrow=1;
    *playercolumn=1;

    *ghostrow=5;
    *ghostcolumn=5;

    *turnsLeft=MAX_TURNS;

    *switch1=0;
    *switch2=0;
    *door=0;
    *puzzle=0;
}

void displayGame(char gameName[],char playerName[],int level,int score,int moves,int loop,int turnsLeft,int playerrow,int playercolumn,int ghostrow,int ghostcolumn,int switch1,int switch2,int door,char map[8][10])
{
    clearConsole();

    printf("========================================\n");
    printf("                %s\n",gameName);
    printf("             PUZZLE ADVENTURE\n");
    printf("========================================\n");

    printf("\nPLAYER DETAILS\n");
    printf("----------------------------------------\n");
    printf(" Player Name : %s\n",playerName);
    printf(" Level       : %d\n",level);
    printf(" Score       : %d\n",score);
    printf(" Moves       : %d\n",moves);
    printf(" Loop        : %d/%d\n",loop,MAX_LOOPS);
    printf(" Turns Left  : %d\n",turnsLeft);
    printf("----------------------------------------\n");

    printf("\n       EXPLORE - SOLVE - ESCAPE\n\n");

    for(int i=0;i<8;i++)
    {
        printf(" ");

        for(int j=0;j<9;j++)
        {
            if(i==playerrow && j==playercolumn && i==ghostrow && j==ghostcolumn)
                printf("X ");
            else if(i==playerrow && j==playercolumn)
                printf("P ");
            else if(i==ghostrow && j==ghostcolumn)
                printf("G ");
            else if(i==1 && j==7 && switch1==1)
                printf("s ");
            else if(i==3 && j==6 && switch2==1)
                printf("s ");
            else if(i==5 && j==6 && door==1)
                printf(". ");
            else
                printf("%c ",map[i][j]);
        }

        printf("\n");
    }

    printf("\n----------------------------------------\n");
    printf("Switch 1 : %s\n",switch1?"ACTIVE":"INACTIVE");
    printf("Switch 2 : %s\n",switch2?"ACTIVE":"INACTIVE");
    printf("Door     : %s\n",door?"OPEN":"LOCKED");
    printf("Ghost    : HUNTING\n");

    printf("\n----------------------------------------\n");
    printf("CONTROLS\n");
    printf("W = Up | S = Down\n");
    printf("A = Left | D = Right\n");
    printf("Q = Quit\n");
    printf("----------------------------------------\n");
    printf("ACTION: Enter your move: ");

    fflush(stdout);
}

int main()
{
    char gameName[]="E C H O";
    char playerName[]="Player 1";
    char move;

    int level=1;
    int score=0;
    int moves=0;
    int loop=1;
    int turnsLeft=MAX_TURNS;

    int door=0;
    int switch1=0;
    int switch2=0;
    int puzzle=0;

    int ghostrow=5;
    int ghostcolumn=5;
    int ghostCaught=0;

    int playerrow=1;
    int playercolumn=1;

    int screenUpdate=1;

    DWORD lastGhostMove=GetTickCount();
    DWORD ghostInterval=1200;

    char map[8][10]={
        "#########",
        "#......S#",
        "#.###...#",
        "#...#.S.#",
        "#.#...#.#",
        "#.....D##",
        "######E##",
        "#########"
    };

    HANDLE console=GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;

    GetConsoleCursorInfo(console,&cursorInfo);
    cursorInfo.bVisible=FALSE;
    SetConsoleCursorInfo(console,&cursorInfo);

    while(1)
    {
        DWORD currentTime=GetTickCount();

        if(currentTime-lastGhostMove>=ghostInterval)
        {
            ghostCaught=moveGhost(
                &ghostrow,
                &ghostcolumn,
                playerrow,
                playercolumn,
                map,
                door
            );

            lastGhostMove=currentTime;
            screenUpdate=1;
        }

        if(ghostrow==playerrow && ghostcolumn==playercolumn)
            ghostCaught=1;

        if(ghostCaught)
        {
            clearConsole();

            printf("\n========================================\n");
            printf("          THE GHOST CAUGHT YOU!\n");
            printf("========================================\n");

            Sleep(1500);

            if(loop>=MAX_LOOPS)
            {
                printf("\nMAXIMUM LOOPS REACHED!");
                printf("\nGAME OVER!");
                Sleep(2000);
                break;
            }

            resetLoop(&loop,&playerrow,&playercolumn,&ghostrow,&ghostcolumn,&turnsLeft,&switch1,&switch2,&door,&puzzle);

            lastGhostMove=GetTickCount();
            ghostCaught=0;
            screenUpdate=1;

            continue;
        }

        if(turnsLeft<=0)
        {
            clearConsole();

            printf("\n========================================\n");
            printf("             TIME LOOP EXPIRED!\n");
            printf("========================================\n");

            Sleep(1500);

            if(loop>=MAX_LOOPS)
            {
                printf("\nMAXIMUM LOOPS REACHED!");
                printf("\nGAME OVER!");
                Sleep(2000);
                break;
            }

            resetLoop(&loop,&playerrow,&playercolumn,&ghostrow,&ghostcolumn,&turnsLeft,&switch1,&switch2,&door,&puzzle);

            lastGhostMove=GetTickCount();
            screenUpdate=1;

            continue;
        }

        if(playerrow==6 && playercolumn==6 && door==1)
        {
            clearConsole();

            printf("\n========================================\n");
            printf("            LEVEL COMPLETED!\n");
            printf("========================================\n");
            printf("\nCongratulations! You escaped!");

            Sleep(2000);
            break;
        }

        if(screenUpdate)
        {
            displayGame(gameName,playerName,level,score,moves,loop,turnsLeft,playerrow,playercolumn,ghostrow,ghostcolumn,switch1,switch2,door,map);
            screenUpdate=0;
        }

        if(_kbhit())
        {
            move=toupper(_getch());

            int nextrow=playerrow;
            int nextcolumn=playercolumn;

            switch(move)
            {
                case 'W': nextrow--; break;
                case 'A': nextcolumn--; break;
                case 'S': nextrow++; break;
                case 'D': nextcolumn++; break;

                case 'Q':
                    cursorInfo.bVisible=TRUE;
                    SetConsoleCursorInfo(console,&cursorInfo);
                    printf("\nExiting game...");
                    return 0;

                default:
                    continue;
            }

            if(nextrow>=0 && nextrow<8 && nextcolumn>=0 && nextcolumn<9 &&
               map[nextrow][nextcolumn]!='#' &&
               (map[nextrow][nextcolumn]!='D' || door==1))
            {
                playerrow=nextrow;
                playercolumn=nextcolumn;

                moves++;
                turnsLeft--;

                checkPuzzle(playerrow,playercolumn,&switch1,&switch2,&door,&puzzle);

                screenUpdate=1;
            }
        }

        Sleep(30);
    }

    cursorInfo.bVisible=TRUE;
    SetConsoleCursorInfo(console,&cursorInfo);

    return 0;
}