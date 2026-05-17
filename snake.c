#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>

#define WIDTH 100
#define HEIGHT 100

int gameOver;
int x, y, fruitX, fruitY, score;
int tailX[100], tailY[100];
int nTail;

enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
enum eDirection dir;

void SetColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void Setup() {
    gameOver = 0;
    dir = STOP;
    x = WIDTH / 2;
    y = HEIGHT / 2;
    fruitX = rand() % (WIDTH - 2) + 1;
    fruitY = rand() % (HEIGHT - 2) + 1;
    score = 0;
    nTail = 0;
}

void Draw() {
    // স্ক্রিনফ্লিকার বা টেক্সট জমা হওয়া বন্ধ করতে এবার সরাসরি স্ক্রিন ক্লিয়ার করা হচ্ছে
    system("cls");

    // Top border
    SetColor(10);
    for (int i = 0; i < WIDTH + 2; i++) printf("*");
    printf("\n");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH + 2; j++) {
            if (j == 0 || j == WIDTH + 1) {
                SetColor(10);
                printf("*");
            } else if (i == y && j == x) {
                SetColor(11);
                printf("O");
            } else if (i == fruitY && j == fruitX) {
                SetColor(12);
                printf("+");
            } else {
                int isTail = 0;
                for (int k = 0; k < nTail; k++) {
                    if (tailX[k] == j && tailY[k] == i) {
                        SetColor(11);
                        printf("o");
                        isTail = 1;
                        break;
                    }
                }
                if (!isTail) printf(" ");
            }
        }
        printf("\n");
    }

    // Bottom border
    SetColor(10);
    for (int i = 0; i < WIDTH + 2; i++) printf("*");
    printf("\n");

    SetColor(14);
    printf("SCORE: %d\n", score);
    SetColor(7);
    printf("Use W, A, S, D to move. Press X to exit.\n");
}

void Input() {
    if (_kbhit()) {
        switch (_getch()) {
            case 'a': case 'A': if (dir != RIGHT) dir = LEFT; break;
            case 'd': case 'D': if (dir != LEFT) dir = RIGHT; break;
            case 'w': case 'W': if (dir != DOWN) dir = UP; break;
            case 's': case 'S': if (dir != UP) dir = DOWN; break;
            case 'x': case 'X': gameOver = 1; break;
        }
    }
}

void Logic() {
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;
    tailX[0] = x;
    tailY[0] = y;

    for (int i = 1; i < nTail; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    switch (dir) {
        case LEFT:  x--; break;
        case RIGHT: x++; break;
        case UP:    y--; break;
        case DOWN:  y++; break;
        default:    break;
    }

    if (x >= WIDTH + 1 || x <= 0 || y >= HEIGHT || y < 0) gameOver = 1;

    for (int i = 0; i < nTail; i++) {
        if (tailX[i] == x && tailY[i] == y) gameOver = 1;
    }

    if (x == fruitX && y == fruitY) {
        score += 10;
        nTail++;
        fruitX = rand() % (WIDTH - 2) + 1;
        fruitY = rand() % (HEIGHT - 2) + 1;
    }
}

int main() {
    Setup();
    while (!gameOver) {
        Draw();
        Input();
        Logic();
        Sleep(80); // খেলার গতি সামান্য কমানো হয়েছে যাতে দেখতে সুবিধা হয়
    }

    system("cls");
    SetColor(12);
    printf("\n\n\n\tGAME OVER!\n");
    SetColor(14);
    printf("\tFinal Score: %d\n\n\n", score);
    SetColor(7);

    return 0;
}
