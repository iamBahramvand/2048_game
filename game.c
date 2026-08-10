#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 4

void printBoard(int a[SIZE][SIZE]);
void initializeBoard(int a[SIZE][SIZE]);
int calculateTotal(int a[SIZE][SIZE]);
void moveLeft(int a[SIZE][SIZE]);
void moveRight(int a[SIZE][SIZE]);
void moveUp(int a[SIZE][SIZE]);
void moveDown(int a[SIZE][SIZE]);
void addRandom(int a[SIZE][SIZE]);
int checklose(int a[SIZE][SIZE]);
void handleInput(int table[SIZE][SIZE]);

void printBoard(int table[SIZE][SIZE]) {
    printf("****************************************\n");
    printf("Your Score: %d\n", calculateTotal(table));
    printf("--------------------\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (table[i][j] == 0) {
                printf("|    ");
            } else {
                printf("|%4d", table[i][j]);
            }
        }
        printf("|\n");
    }
    printf("--------------------\n");
    printf("Move (w/a/s/d) or Quit , Back, New Start(Q, B, N): ");
}
/*inisialize all parts by zero*/
void initializeBoard(int table[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            table[i][j] = 0;
        }
    }
    addRandom(table);
    addRandom(table);
}
/*adding a random number to a random place that inisialize by zero*/
void addRandom(int table[SIZE][SIZE]) {
    int emptyCells[16][2];
    int emptyCount = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (table[i][j] == 0) {
                emptyCells[emptyCount][0] = i;
                emptyCells[emptyCount][1] = j;
                emptyCount++;
            }
        }
    }

    if (emptyCount > 0) {
        int randomIndex = rand() % emptyCount;
        int row = emptyCells[randomIndex][0];
        int col = emptyCells[randomIndex][1];
        table[row][col] = (rand() % 2 + 1) * 2;
    }
}
/*sum all part and retuen the result*/
int calculateTotal(int table[SIZE][SIZE]) {
    int sum = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            sum += table[i][j];
        }
    }
    return sum;
}

/*move all part to left and then sum the parts that are inisialize by the same number */

void moveLeft(int table[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        int compressed[SIZE] = {0};
        int pos = 0;

        for (int j = 0; j < SIZE; j++) {
            if (table[i][j] != 0) {
                if (pos > 0 && compressed[pos - 1] == table[i][j]) {
                    compressed[pos - 1] *= 2;
                } else {
                    compressed[pos++] = table[i][j];
                }
            }
        }

        for (int j = 0; j < SIZE; j++) {
            table[i][j] = compressed[j];
        }
    }
}

/*move all part to right and then sum the parts that are inisialize by the same number */

void moveRight(int table[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        int compressed[SIZE] = {0};
        int pos = 3;

        for (int j = 3; j >= 0; j--) {
            if (table[i][j] != 0) {
                if (pos < 3 && compressed[pos + 1] == table[i][j]) {
                    compressed[pos + 1] *= 2;
                } else {
                    compressed[pos--] = table[i][j];
                }
            }
        }

        for (int j = 0; j < SIZE; j++) {
            table[i][j] = compressed[j];
        }
    }
}

/*move all part to up and then sum the parts that are inisialize by the same number */

void moveUp(int table[SIZE][SIZE]) {
    for (int j = 0; j < SIZE; j++) {
        int compressed[SIZE] = {0};
        int pos = 0;

        for (int i = 0; i < SIZE; i++) {
            if (table[i][j] != 0) {
                if (pos > 0 && compressed[pos - 1] == table[i][j]) {
                    compressed[pos - 1] *= 2;
                } else {
                    compressed[pos++] = table[i][j];
                }
            }
        }

        for (int i = 0; i < SIZE; i++) {
            table[i][j] = compressed[i];
        }
    }
}

/*move all part to down and then sum the parts that are inisialize by the same number */

void moveDown(int table[SIZE][SIZE]) {
    for (int j = 0; j < SIZE; j++) {
        int compressed[SIZE] = {0};
        int pos = 3;

        for (int i = 3; i >= 0; i--) {
            if (table[i][j] != 0) {
                if (pos < 3 && compressed[pos + 1] == table[i][j]) {
                    compressed[pos + 1] *= 2;
                } else {
                    compressed[pos--] = table[i][j];
                }
            }
        }

        for (int i = 0; i < SIZE; i++) {
            table[i][j] = compressed[i];
        }
    }
}
/*check that we have move  to parts or not by checking next row and collom*/
int checklose(int table[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (table[i][j] == 0) return 0;
            if (j < 3 && table[i][j] == table[i][j + 1]) return 0;
            if (i < 3 && table[i][j] == table[i + 1][j]) return 0;
        }
    }
    return 1;
}
/*if we have 2048 to any rows or colloms we retuen 0*/
int checkwin(int table[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (table[i][j] >= 2048) return 1;
        }
    }
    return 0;
}
/*saving all part for backward */
void save(int table[SIZE][SIZE] , int backtable[SIZE][SIZE])
{
    for (int i = 0 ; i < SIZE ; i++){
        for (int j = 0; j < SIZE ; j++)
        {
        backtable[i][j] = table[i][j];
        }
    }
}
/*inisialize our part to our past table*/
void restoreState(int current[SIZE][SIZE], int backup[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            current[i][j] = backup[i][j];
        }
    }
}
/*handeling and inisiallize all inputs*/

void handleInput(int table[SIZE][SIZE]) {
    initializeBoard(table);
    int backtable[SIZE][SIZE];
    save(table , backtable);
    printBoard(table);

    char input;
    while (!checklose(table) && !checkwin(table) ) {
        scanf(" %c", &input);
        switch (input) {
            case 'a':
                save(table , backtable);
                moveLeft(table);
                addRandom(table);
                break;
            case 'd':
                save(table , backtable);
                moveRight(table);
                addRandom(table);
                break;
            case 'w':
                save(table , backtable);
                moveUp(table);
                addRandom(table);
                break;
            case 's':
                save(table , backtable);
                moveDown(table);
                addRandom(table);
                break;
            case 'Q':
                printf("Goodbye!\n");
                return;
            case 'N':
                initializeBoard(table);
                printf("new game started :) hope to enjoy \n");
                break;
            case 'B':
            restoreState(table, backtable);
            break;
            default:
                printf("Invalid input!\n");
                continue;
        }
        printBoard(table);
    }
    if(checkwin){
    printf("you win :) \n");
    printBoard(table);
    }
    printf("Game Over!\n");
}

int main() {
    srand(time(0));
    int table[SIZE][SIZE];
    handleInput(table);
    return 0;
}
