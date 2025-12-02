#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>

// Move cursor without clearing screen
void gotoXY(int x, int y) {
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

// Hide blinking cursor
void hideCursor() {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursor;
    cursor.dwSize = 1;
    cursor.bVisible = FALSE;
    SetConsoleCursorInfo(out, &cursor);
}

int main() {
    hideCursor();

    // ----- START MENU -----
    system("cls");
    printf("\n\n");
    printf("        DODGE GAME\n");
    printf("   ---------------------\n\n");
    printf("   Use LEFT & RIGHT arrows to move\n");
    printf("   Press enter  to start...\n");

    while (1) {
        if (_kbhit()) {
            if (getch() == 13) break;   // ENTER key
        }
    }

    srand(time(0));

    int x = 0;                 // player lane
    int step = 0;              // falling obstacle vertical pos
    int obstaclePos = rand() % 3;
    int score = 0;
    int speed = 140;

    while (1) {

        // -------- INPUT --------
        if (_kbhit()) {
            char ch = getch();

            if (ch == 75 && x!=0) x--;  // left
            if (ch == 77 && x!=2) x++;  // right
        }

        // -------- RENDER --------
        gotoXY(0, 0);

        printf(" SCORE: %d\n", score);
        printf("|--- --- ---|\n");

        for (int i = 0; i < 10; i++) {
            if (i == step) {
                if (obstaclePos == 0)
             
                

                    printf("| %c        |\n", 159);
                else if (obstaclePos == 1)
                    printf("|     %c    |\n", 200);
                else
                    printf("|         %c|\n", 201);
            } else {
                printf("|          |\n");
            }
        }

        // player
        if (x == 0) printf("| %c         |\n", 200);
        if (x == 1) printf("|     %c     |\n",201);
        if (x == 2) printf("|         %c|\n", 213);

        // -------- COLLISION --------
        if (step == 10 && obstaclePos == x) {
            gotoXY(0, 15);
            printf("\n\n   GAME OVER!\n");
            printf("   FINAL SCORE: %d\n\n", score);
            //game over sound 
         
         Beep(300,400);
         printf("\n\n GAME OVER!\n");
         printf(" FINAL SCORE : %d\n\n");
            break;
        }

        // -------- MOVEMENT, SPEED --------
        Sleep(speed);

        if (step < 10) {
            step++;
        } else {
            step = 0;
            obstaclePos = rand() % 3;
            score++;

            if (speed > 50) speed -= 4;  // increases difficulty
        }
    }

    return 0;
}



  
  