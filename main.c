#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <conio.h>

#define ROWS 8
#define COLUMNS 9
#define LEVEL_COUNT 5
#define MAX_TURNS 20
#define MAX_LOOPS 3
#define MAX_GHOSTS (MAX_LOOPS - 1)

struct Position
{
    int row;
    int column;
};

struct LevelLayout
{
    struct Position start;
    struct Position switches[2];
    struct Position door;
    struct Position exit;
};

struct Level
{
    char name[40];
    char intro[180];
    char ending[180];
    int turnLimit;
    struct LevelLayout layout;
    char map[ROWS][COLUMNS + 1];
};

struct Ghost
{
    struct Position position;
    char actions[MAX_TURNS];
    int actionCount;
    int actionIndex;
};

struct Level levels[LEVEL_COUNT] =
{
    {
        "The Awakening",
        "You wake inside an abandoned research facility. A strange machine is still running.",
        "The first door opens. A message appears: YOUR ACTIONS ARE NOT FORGOTTEN.",
        20,
        {
            {1,1}, {{1,7},{3,6}}, {5,6}, {6,6}
        },
        {
            "#########",
            "#......S#",
            "#.###...#",
            "#...#.S.#",
            "#.#...#.#",
            "#.....D##",
            "######E##",
            "#########"
        }
    },
    {
        "Dual Synchronization",
        "The facility remembers your movements. Use an echo to help activate both switches.",
        "Two signals become one. The system identifies you as SUBJECT 02.",
        20,
        {
            {1,1}, {{1,7},{3,1}}, {5,7}, {6,7}
        },
        {
            "#########",
            "#......S#",
            "#.###.#.#",
            "#S..#...#",
            "#.#...#.#",
            "#......D#",
            "#######E#",
            "#########"
        }
    },
    {
        "The Paradox",
        "You hear two sets of footsteps. One belongs to you. The other belongs to your past.",
        "The echoes overlap. The facility warns: TIMELINE INSTABILITY INCREASING.",
        20,
        {
            {1,1}, {{1,7},{5,1}}, {5,7}, {6,7}
        },
        {
            "#########",
            "#......S#",
            "#.###.#.#",
            "#...#...#",
            "#.#.#.#.#",
            "#S.....D#",
            "#######E#",
            "#########"
        }
    },
    {
        "Forgotten Memories",
        "Fragments of old experiments cover the walls. The echoes now move together.",
        "A hidden recording reveals that the experiment was designed to copy human memory.",
        20,
        {
            {1,1}, {{3,1},{1,7}}, {5,7}, {6,7}
        },
        {
            "#########",
            "#......S#",
            "#.###.#.#",
            "#S..#...#",
            "#.#...#.#",
            "#......D#",
            "#######E#",
            "#########"
        }
    },
    {
        "The Final Echo",
        "The central chamber is ahead. Every previous movement has led you here.",
        "The machine falls silent. You were not being chased by a monster. You were being followed by every version of yourself.",
        20,
        {
            {1,1}, {{1,7},{5,1}}, {5,7}, {6,7}
        },
        {
            "#########",
            "#......S#",
            "#.###.#.#",
            "#...#...#",
            "#.#.#.#.#",
            "#S.....D#",
            "#######E#",
            "#########"
        }
    }
};

int samePosition(struct Position a, struct Position b)
{
    return a.row == b.row && a.column == b.column;
}

int validMove(int row, int column, struct Level *level, int doorOpen)
{
    if(row < 0 || row >= ROWS || column < 0 || column >= COLUMNS)
        return 0;

    if(level->map[row][column] == '#')
        return 0;

    if(level->map[row][column] == 'D' && doorOpen == 0)
        return 0;

    return 1;
}

void checkPuzzle(struct Position position, struct Level *level,
                 int *switch1, int *switch2, int *door)
{
    if(samePosition(position, level->layout.switches[0]))
        *switch1 = 1;

    if(samePosition(position, level->layout.switches[1]))
        *switch2 = 1;

    if(*switch1 == 1 && *switch2 == 1)
        *door = 1;
}

void checkAllSwitches(struct Position player, struct Ghost ghosts[], int ghostCount,struct Level *level, int *switch1, int *switch2, int *door)
{
    int i;

    checkPuzzle(player, level, switch1, switch2, door);

    for(i = 0; i < ghostCount; i++)
    {
        if(ghosts[i].actionIndex > 0)
            checkPuzzle(ghosts[i].position, level, switch1, switch2, door);
    }
}


void moveGhosts(struct Ghost ghosts[], int ghostCount,
                struct Level *level, int door)
{
    int i;
    int nextRow, nextColumn;
    char input;
    for(i = 0; i < ghostCount; i++)
    {
        if(ghosts[i].actionIndex < ghosts[i].actionCount)
        {
            input = ghosts[i].actions[ghosts[i].actionIndex];

            nextRow = ghosts[i].position.row;
            nextColumn = ghosts[i].position.column;

            if(input == 'W') nextRow--;
            else if(input == 'S') nextRow++;
            else if(input == 'A') nextColumn--;
            else if(input == 'D') nextColumn++;

            if(validMove(nextRow, nextColumn, level, door))
            {
                ghosts[i].position.row = nextRow;
                ghosts[i].position.column = nextColumn;
            }

            ghosts[i].actionIndex++;
        }	
    }
}

int ghostAt(struct Ghost ghosts[], int ghostCount, int row, int column)
{
    int i;

    for(i = 0; i < ghostCount; i++)
    {
        if(ghosts[i].actionIndex > 0 &&
           ghosts[i].position.row == row &&
           ghosts[i].position.column == column)
           return 1;
    }

    return 0;
}

void displayGame(int levelNumber, int score, int moves, int loop, int turnsLeft,
                 struct Position player, struct Ghost ghosts[], int ghostCount,
                 int switch1, int switch2, int door, struct Level *level)
{
    int i, j;
    char symbol;
    system("cls");
    printf("==================================================\n");
    printf("                    E C H O\n");
    printf("                 THE MEMORY LOOP\n");
    printf("==================================================\n");
    printf("Level: %d/%d  %-25s Score: %d\n",
           levelNumber, LEVEL_COUNT, level->name, score);
    printf("Loop: %d/%d     Moves: %-4d     Turns left: %-4d\n",
           loop, MAX_LOOPS, moves, turnsLeft);
    printf("--------------------------------------------------\n\n");
    for(i = 0; i < ROWS; i++)
    {
        for(j = 0; j < COLUMNS; j++)
        {
            if(player.row == i && player.column == j &&
               ghostAt(ghosts, ghostCount, i, j))
                symbol = 'X';
            else if(player.row == i && player.column == j)
                symbol = 'P';
            else if(ghostAt(ghosts, ghostCount, i, j))
                symbol = 'G';
            else if(i == level->layout.switches[0].row &&
                    j == level->layout.switches[0].column && switch1)
                symbol = 's';
            else if(i == level->layout.switches[1].row &&
                    j == level->layout.switches[1].column && switch2)
                symbol = 's';
            else if(i == level->layout.door.row &&
                    j == level->layout.door.column && door)
                symbol = '.';
            else
                symbol = level->map[i][j];

            printf("%c ", symbol);
        }

        printf("\n");
    }

    printf("\n--------------------------------------------------\n");
    printf("Switch 1: %-8s Switch 2: %-8s Door: %s\n",
           switch1 ? "ACTIVE" : "INACTIVE",
           switch2 ? "ACTIVE" : "INACTIVE",
           door ? "OPEN" : "LOCKED");
    printf("Active echoes: %d\n", ghostCount);
    printf("W = Up | A = Left | S = Down | D = Right | Q = Quit\n");
    printf("Your move: ");
}

void showStory(void)
{
    system("cls");
    printf("==================================================\n");
    printf("                 ECHO: THE MEMORY LOOP\n");
    printf("==================================================\n\n");
    printf("You wake inside an abandoned research facility.\n");
    printf("The doors are locked, the halls are empty, and a\n");
    printf("machine continues to record every movement.\n\n");
    printf("When time resets, your previous actions remain.\n");
    printf("They return as echoes - copies of your past self.\n\n");
    printf("The deeper you travel, the more echoes appear.\n");
    printf("Find the switches, open the doors, and discover\n");
    printf("why the facility remembers you.\n\n");
    printf("Press any key to return to the menu...");
    _getch();
}

void showInstructions(void)
{
    system("cls");
    printf("================ HOW TO PLAY ================\n\n");
    printf("P  = Player\nG  = Previous-loop echo\nX  = Player caught by an echo\n");
    printf("#  = Wall\nS  = Switch\nD  = Locked door\nE  = Exit\n\n");
    printf("Use W, A, S and D to move. Invalid moves do not\n");
    printf("consume turns. Activate both switches to open\n");
    printf("the door. Reach E to complete the level.\n\n");
    printf("When a loop ends, your valid moves are saved.\n");
    printf("A ghost replays those moves in the next loop.\n");
    printf("Each valid player move advances every echo once.\n");
    printf("Invalid moves do not advance echoes.\n\n");
    printf("You have 3 loops per level.\n\n");
    printf("Press any key to return to the menu...");
    _getch();
}

int mainMenu(void)
{
    int choice;

    while(1)
    {
        system("cls");
        printf("==================================================\n");
        printf("                       E C H O\n");
        printf("                  THE MEMORY LOOP\n");
        printf("==================================================\n\n");
        printf("                 1. NEW GAME\n");
        printf("                 2. HOW TO PLAY\n");
        printf("                 3. STORY\n");
        printf("                 4. EXIT\n\n");
        printf("==================================================\n");
        printf("                 EVERY ACTION REMAINS\n\n");
        printf("Select: ");

        if(scanf("%d", &choice) != 1)
        {
            while(getchar() != '\n')
                ;
            continue;
        }
        while(getchar() != '\n')
            ;

        if(choice == 1)
            return 1;
        else if(choice == 2)
            showInstructions();
        else if(choice == 3)
            showStory();
        else if(choice == 4)
            return 0;
    }
}

int runLevel(int levelNumber, int *totalScore)
{
    struct Level *level = &levels[levelNumber - 1];
    struct Position player = level->layout.start;
    struct Ghost ghosts[MAX_GHOSTS];
    char currentActions[MAX_TURNS];
    int actionCount = 0;
    int ghostCount = 0;
    int loop = 1;
    int turnsLeft = level->turnLimit;
    int moves = 0;
    int switch1 = 0;
    int switch2 = 0;
    int door = 0;
    int caught;
    int i;
    int nextRow, nextColumn;
    char input;

    for(i = 0; i < MAX_GHOSTS; i++)
    {
        ghosts[i].position = level->layout.start;
        ghosts[i].actionCount = 0;
        ghosts[i].actionIndex = 0;
    }

    system("cls");
    printf("LEVEL %d: %s\n\n", levelNumber, level->name);
    printf("%s\n\n", level->intro);
    printf("Press any key to enter the facility...");
    _getch();

    while(1)
    {
        displayGame(levelNumber, *totalScore, moves, loop, turnsLeft,
                    player, ghosts, ghostCount, switch1, switch2, door, level);

        input = (char)toupper(_getch());

        nextRow = player.row;
        nextColumn = player.column;

        if(input == 'W') nextRow--;
        else if(input == 'S') nextRow++;
        else if(input == 'A') nextColumn--;
        else if(input == 'D') nextColumn++;
        else if(input == 'Q')
            return -1;
        else
            continue;

	        if(!validMove(nextRow, nextColumn, level, door))
            continue;

        player.row = nextRow;
        player.column = nextColumn;

        if(actionCount < MAX_TURNS)
        {
            currentActions[actionCount] = input;
            actionCount++;
        }

        moves++;
        turnsLeft--;

        moveGhosts(ghosts, ghostCount, level, door);

        checkAllSwitches(player, ghosts, ghostCount, level,
                         &switch1, &switch2, &door);

        caught = 0;

        for(i = 0; i < ghostCount; i++)
        {
            if(ghosts[i].actionIndex > 0 &&
               samePosition(player, ghosts[i].position))
                caught = 1;
        }

        if(caught)
        {
            system("cls");
            printf("\n\nAN ECHO CAUGHT YOU!\n");
            printf("Press any key to continue...");
            _getch();

            if(loop >= MAX_LOOPS)
                return 0;

            ghosts[ghostCount].position = level->layout.start;
            ghosts[ghostCount].actionCount = actionCount;
            ghosts[ghostCount].actionIndex = 0;

            for(i = 0; i < actionCount; i++)
                ghosts[ghostCount].actions[i] = currentActions[i];

            ghostCount++;

            loop++;
            player = level->layout.start;
            turnsLeft = level->turnLimit;
            actionCount = 0;
            switch1 = 0;
            switch2 = 0;
            door = 0;

            for(i = 0; i < ghostCount; i++)
            {
                ghosts[i].position = level->layout.start;
                ghosts[i].actionIndex = 0;
            }

            continue;
        }

        if(turnsLeft <= 0)
        {
            system("cls");
            printf("\n\nTIME LOOP EXPIRED!\n");
            printf("Press any key to continue...");
            _getch();

            if(loop >= MAX_LOOPS)
                return 0;

            ghosts[ghostCount].position = level->layout.start;
            ghosts[ghostCount].actionCount = actionCount;
            ghosts[ghostCount].actionIndex = 0;

            for(i = 0; i < actionCount; i++)
                ghosts[ghostCount].actions[i] = currentActions[i];

            ghostCount++;

            loop++;
            player = level->layout.start;
            turnsLeft = level->turnLimit;
            actionCount = 0;
            switch1 = 0;
            switch2 = 0;
            door = 0;

            for(i = 0; i < ghostCount; i++)
            {
                ghosts[i].position = level->layout.start;
                ghosts[i].actionIndex = 0;
            }

            continue;
        }

        if(samePosition(player, level->layout.exit) && door == 1)
        {
            system("cls");
            printf("==================================================\n");
            printf("                 LEVEL %d COMPLETED!\n", levelNumber);
            printf("==================================================\n\n");
            printf("%s\n\n", level->ending);

            *totalScore += 100 + turnsLeft * 5;

            printf("Score earned: %d\n", 100 + turnsLeft * 5);
            printf("Total score: %d\n\n", *totalScore);
            printf("Press any key to continue...");
            _getch();

            return 1;
        }
    }
}

int main(void)
{
    int choice;
    int level;
    int score = 0;
    int result;

    while(1)
    {
        choice = mainMenu();

        if(choice == 0)
            break;

        score = 0;

        for(level = 1; level <= LEVEL_COUNT; level++)
        {
            result = runLevel(level, &score);

            if(result == -1)
                break;

            if(result == 0)
            {
                system("cls");
                printf("==================================================\n");
                printf("                    GAME OVER\n");
                printf("==================================================\n\n");
                printf("You could not escape this timeline.\n");
                printf("Final score: %d\n\n", score);
                printf("Press any key to return to the main menu...");
                _getch();
                break;
            }
        }

        if(level > LEVEL_COUNT)
        {
            system("cls");
            printf("==================================================\n");
            printf("                 ECHO COMPLETED\n");
            printf("==================================================\n\n");
            printf("You escaped the research facility.\n\n");
            printf("FINAL STORY:\n");
            printf("The machine was not creating copies of you.\n");
            printf("It was preserving every version of you that\n");
            printf("had failed to escape. Every echo was a memory.\n\n");
            printf("Final score: %d\n\n", score);
            printf("Press any key to return to the main menu...");
            _getch();
        }
    }

    system("cls");
    printf("Thank you for playing ECHO: THE MEMORY LOOP.\n");

    return 0;
}
