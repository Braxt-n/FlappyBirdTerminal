#include "Bird.h"
#include <time.h>
#include <string>
#include <cstdlib>
void Bird::printBird() {

    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 17; j++) {
            colours[(i * nScreenWidth) + playerY * nScreenWidth + j + playerX] = arrColors[i][j];
            screen[(i * nScreenWidth) + playerY * nScreenWidth + j + playerX] = arr[i][j];
        }
    }

}

void Bird::printBirdRising() {

    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 17; j++) {
            colours[(i * nScreenWidth) + playerY * nScreenWidth + j + playerX] = risingColors[i][j];
            screen[(i * nScreenWidth) + playerY * nScreenWidth + j + playerX] = birdRising[i][j];
        }
    }
}






void Bird::clearBird() {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 17; j++) {
            colours[(i * nScreenWidth) + playerY * nScreenWidth + j + playerX] = BACKGROUND_BLUE | BACKGROUND_INTENSITY | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
            screen[(i * nScreenWidth) + playerY * nScreenWidth + j + playerX] = ' ';
        }
    }
}
void Bird::printTower(int towerNum) {
    if (towerX[towerNum] > 0) {
        for (int i = 0; i < towerEndUpper[towerNum]; i++) {
            for (int j = 0; j < towerWidth; j++) {
                colours[(i * nScreenWidth) + j + towerX[towerNum]] = BACKGROUND_GREEN | BACKGROUND_INTENSITY | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
                screen[(i * nScreenWidth) + j + towerX[towerNum]] = '.';
                if (towerEndUpper[towerNum] - i < 5 && j == towerWidth-1) {
                    colours[(i * nScreenWidth) + j + towerX[towerNum]+1] = BACKGROUND_GREEN | BACKGROUND_INTENSITY | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
                    colours[(i * nScreenWidth) + j + towerX[towerNum]-15] = BACKGROUND_GREEN | BACKGROUND_INTENSITY | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
                    screen[(i * nScreenWidth) + j + towerX[towerNum] + 1] = '.';
                    screen[(i * nScreenWidth) + j + towerX[towerNum] - 15] = '.';
                }
                if (towerEndUpper[towerNum] - i == 5) {
                    colours[(i * nScreenWidth) + j + towerX[towerNum]] = BACKGROUND_GREEN | BACKGROUND_INTENSITY | FOREGROUND_GREEN ;
                    screen[(i * nScreenWidth) + j + towerX[towerNum]] = wchar_t(9603);
                }
            }
        }
        towerStartLower[towerNum] = towerEndUpper[towerNum];
        towerStartLower[towerNum] += 18;
        for (int i = towerStartLower[towerNum]; i < 47; i++) {
            for (int j = 0; j < towerWidth; j++) {
                colours[(i * nScreenWidth)  + j + towerX[towerNum]] = BACKGROUND_GREEN | BACKGROUND_INTENSITY | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
                screen[(i * nScreenWidth) + j + towerX[towerNum]] = '.';
                if ( i < towerStartLower[towerNum] + 5 && j == towerWidth - 1) {
                    colours[(i * nScreenWidth) + j + towerX[towerNum] + 1] = BACKGROUND_GREEN | BACKGROUND_INTENSITY | FOREGROUND_GREEN|FOREGROUND_INTENSITY ;
                    colours[(i * nScreenWidth) + j + towerX[towerNum] - 15] = BACKGROUND_GREEN | BACKGROUND_INTENSITY | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
                    screen[(i * nScreenWidth) + j + towerX[towerNum] + 1] = '.';
                    screen[(i * nScreenWidth) + j + towerX[towerNum] - 15] = '.';
                }
                if (i == towerStartLower[towerNum] + 5) {
                    colours[(i * nScreenWidth) + j + towerX[towerNum]] = BACKGROUND_GREEN | BACKGROUND_INTENSITY | FOREGROUND_GREEN;
                    screen[(i * nScreenWidth) + j + towerX[towerNum]] = wchar_t(9600);
                }
            }
        }
    }
    
}
void Bird::clearTowerParcel(int towerNum) {
    if (towerX[towerNum] > 0) {



    for (int i = 0; i < towerEndUpper[towerNum]; i++) {
        for (int j = 0; j < towerWidth; j++) {
            colours[(i * nScreenWidth)  + j + towerX[towerNum]] = BACKGROUND_BLUE | BACKGROUND_INTENSITY | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
            screen[(i * nScreenWidth) + j + towerX[towerNum]] = ' ';
            if (towerEndUpper[towerNum] - i < 5 && j == towerWidth - 1) {
                colours[(i * nScreenWidth) + j + towerX[towerNum] + 1] = BACKGROUND_BLUE | BACKGROUND_INTENSITY | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
                colours[(i * nScreenWidth) + j + towerX[towerNum] - 15] = BACKGROUND_BLUE | BACKGROUND_INTENSITY | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
                screen[(i * nScreenWidth) + j + towerX[towerNum] + 1] = ' ';
                screen[(i * nScreenWidth) + j + towerX[towerNum] - 15] = ' ';
            }   
        }
    }
    towerStartLower[towerNum] = towerEndUpper[towerNum];
    towerStartLower[towerNum] += 18;
    for (int i = towerStartLower[towerNum]; i < 47; i++) {
        for (int j = 0; j < towerWidth; j++) {
            colours[(i * nScreenWidth)  + j + towerX[towerNum]] = BACKGROUND_BLUE | BACKGROUND_INTENSITY | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
            screen[(i * nScreenWidth) + j + towerX[towerNum]] = ' ';
            if (i < towerStartLower[towerNum] + 5 && j == towerWidth - 1) {
                colours[(i * nScreenWidth) + j + towerX[towerNum] + 1] = BACKGROUND_BLUE | BACKGROUND_INTENSITY | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
                colours[(i * nScreenWidth) + j + towerX[towerNum] - 15] = BACKGROUND_BLUE | BACKGROUND_INTENSITY | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
                screen[(i * nScreenWidth) + j + towerX[towerNum] + 1] = ' ';
                screen[(i * nScreenWidth) + j + towerX[towerNum] - 15] = ' ';
            }

        }
    }
    }
    else {
        towerX[towerNum] = towerStartX;
        points++;
        towerEndUpper[towerNum] = rand() % 25 + 4; // <-- This will generate a number in between 1 and 6
    }

}
bool Bird::checkCollision() {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 17; j++) {
            if (screen[(i * nScreenWidth) + playerY * nScreenWidth + j + playerX] == '.' && colours[(i * nScreenWidth) + playerY * nScreenWidth + j + playerX] != B_B) {
            
                
                return true;
                
            }
        }
    }
    return false;
}