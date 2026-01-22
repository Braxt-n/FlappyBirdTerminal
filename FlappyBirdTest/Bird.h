#pragma once
#include "screenBuffer.h"
#include <time.h>
#include <cstdlib>

// Color Shorthands for Sprites
#define B_B (BACKGROUND_BLUE | BACKGROUND_INTENSITY) // Sky (Transparent area)
#define YEL (BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY) // Bird Body
#define DYEL BACKGROUND_GREEN | BACKGROUND_RED //dark yellow
#define RED (BACKGROUND_RED) // Beak
#define WHT (BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY) // Eyes
#define DWHT (BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE) // Dark white for shading
#define BLK (0) // Black (Pupil)


class Bird : public screenBuffer
{
public:

    

    void printBird();
    void printBirdRising();
    
    void clearBird();
    void printTower(int);
    void clearTowerParcel(int);
    bool checkCollision();
    void addTowerX(int towerNum) {
        towerX[towerNum]--;
    }
    void bufferScreen(wchar_t val, int spot) {
        screen[spot] = val;
    }
    int getPlayerY() {
        return playerY;
    }


    void changePlayerY(float val) {
        fplayery += val;
        playerY = (int)fplayery;
    }


    void changePlayerY(int val, bool add) {
        if (add)
            playerY += val;
        else
            playerY -= val;
    }


    void output() {
        WriteConsoleOutputCharacter(hConsole, screen, nScreenWidth * nScreenHeight, { 0,0 }, &dwBytesWritten);
        WriteConsoleOutputAttribute(hConsole, colours, nScreenWidth * nScreenHeight, { 0,0 }, &dwBytesWritten);
    }
    int getTowerX(int towerNum) {
        return towerX[towerNum];
    }
    bool getExit() {
        return exit;
    }
    void setExitt(bool val) {
        exit = val;
    }
    int getPoints() {
        return points;
    }
    void setPlayerX(int val) {
        playerX = val;
    }
    float getvelocity() {
        return fvelocity;
    }

    // new stuff
    void applyPhysics() {

        

        fvelocity += gravity;
        fplayery += fvelocity;
        playerY = (int)fplayery;

    }
    void jump() {
        if (playerY > 3)
        fvelocity = jumpStrength;
    }
    void printTitle() {

        printWordsToScreen(20 * 209 - 209 * 2 + 209 / 2 - 6 - 32, "  ______ _                           ____  _         _ ", 144);
        printWordsToScreen(20 * 209 + 209 / 2 - 6 - 209 * 1 - 32, " |  ____| |                         |  _ \\(_)       | |", 144);
        printWordsToScreen(20 * 209 + 209 / 2 - 6 - 32, " | |__  | | __ _ _ __  _ __  _   _  | |_) |_ _ __ __| |", 144);
        printWordsToScreen(51 / 2 * 209 + 209 * 1 + 209 / 2 - 6 - 209 * 1 - 32, "                |_|   |_|    |___/                    ", 144);
        printWordsToScreen(51 / 2 * 209 + 209 * 1 + 209 / 2 - 6 - 209 * 2 - 32, "                | |   | |     __/ |                    ", 144);
        printWordsToScreen(51 / 2 * 209 + 209 * 1 + 209 / 2 - 6 - 209 * 3 - 32, " |_|    |_|\\__,_| .__/| .__/ \\__, | |____/|_|_|  \\__,_|", 144);
        printWordsToScreen(51 / 2 * 209 + 209 * 1 + 209 / 2 - 6 - 209 * 4 - 32, " | |    | | (_| | |_) | |_) | |_| | | |_) | | | | (_| |", 144);
        printWordsToScreen(51 / 2 * 209 + 209 * 1 + 209 / 2 - 6 - 209 * 5 - 32, " |  __| | |/ _` | '_ \\| '_ \\| | | | |  _ <| | '__/ _` |", 144);

    }

    

private:

    // new stuff
	float fplayery = 20.0f;
	float fvelocity = 0.0f;
	const float gravity = 0.2f;
	const float jumpStrength = -1.5f;


    // old stuff
    int playerY = 20;
    int playerX = 20;
    int towerWidth = 15;
    int towerStartX = 194;
    int towerX[3] = { towerStartX, towerStartX,towerStartX };
    int towerEndUpper[3] = {15,25,30};
    int towerStartLower[3] = {0,0,0};
    int char1 = 9603;
    int char2 = 9608;
    int char3 = 9600;
    int points = 0;
    bool exit = false;
    wchar_t arr[7][17] = { {' ',' ',' ',' ',' ',' ',wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char1),' ',' ',' ',' ',' '},
    {' ', ' ', ' ',wchar_t(char1),wchar_t(char3), wchar_t(char3), ' ', ' ', wchar_t(char1), wchar_t(char3), ' ', ' ', wchar_t(char3),wchar_t(char1),' ',' ',' '},
    {wchar_t(char1),wchar_t(char3), wchar_t(char3), wchar_t(char3), wchar_t(char3), wchar_t(char1), ' ',' ',wchar_t(char2), ' ', ' ', ' ',wchar_t(char2), ' ',wchar_t(char2), ' ',' '},
    {wchar_t(char2), wchar_t(char1),' ',' ',' ',wchar_t(char1),wchar_t(char2), ' ',' ', wchar_t(char3), wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char2),wchar_t(char1),' ' },
    {' ',wchar_t(char3), wchar_t(char1),wchar_t(char1), wchar_t(char1), wchar_t(char3), wchar_t(char1), wchar_t(char1),wchar_t(char1), wchar_t(char3), wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char3)},
    {' ',' ',wchar_t(char3), wchar_t(char1), wchar_t(char1), ' ', ' ',' ',' ',wchar_t(char3), wchar_t(char1), wchar_t(char1), wchar_t(char1),wchar_t(char1),wchar_t(char1), wchar_t(char3),' '},
    {' ',' ',' ',' ',' ',wchar_t(char3),wchar_t(char3),wchar_t(char3),wchar_t(char3),wchar_t(char3),' ',' ',' ',' ',' ',' ',' '} };

    WORD arrColors[7][17] = { { BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY },
    {BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY},
    {BACKGROUND_BLUE | BACKGROUND_INTENSITY, BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY, BACKGROUND_BLUE, BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_BLUE, BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_BLUE | BACKGROUND_INTENSITY, BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_BLUE | BACKGROUND_INTENSITY, BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_BLUE | BACKGROUND_INTENSITY, BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_BLUE | BACKGROUND_INTENSITY, BACKGROUND_BLUE | BACKGROUND_INTENSITY, BACKGROUND_BLUE | BACKGROUND_INTENSITY, BACKGROUND_BLUE | BACKGROUND_INTENSITY},
    {BACKGROUND_BLUE | BACKGROUND_INTENSITY, BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_RED | FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_INTENSITY | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_RED | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_RED | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_RED | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_RED | FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_INTENSITY | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_RED | BACKGROUND_INTENSITY, BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY, BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_BLUE,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_BLUE | BACKGROUND_INTENSITY, BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY, BACKGROUND_BLUE | BACKGROUND_INTENSITY   },
    {BACKGROUND_BLUE | BACKGROUND_INTENSITY, BACKGROUND_BLUE | BACKGROUND_INTENSITY, BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY, BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY, BACKGROUND_GREEN | BACKGROUND_RED, BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY | FOREGROUND_GREEN | FOREGROUND_RED, BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY | FOREGROUND_GREEN | FOREGROUND_RED, BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY, BACKGROUND_RED,BACKGROUND_RED,BACKGROUND_RED,BACKGROUND_RED,BACKGROUND_RED,BACKGROUND_RED,BACKGROUND_RED, BACKGROUND_BLUE | BACKGROUND_INTENSITY  },
    {BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_GREEN | BACKGROUND_RED,BACKGROUND_GREEN | BACKGROUND_RED,BACKGROUND_GREEN | BACKGROUND_RED,BACKGROUND_GREEN | BACKGROUND_RED,BACKGROUND_GREEN | BACKGROUND_RED,BACKGROUND_GREEN | BACKGROUND_RED,BACKGROUND_GREEN | BACKGROUND_RED, BACKGROUND_RED,BACKGROUND_RED,BACKGROUND_RED,BACKGROUND_RED,BACKGROUND_RED,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY },
    {BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY,BACKGROUND_BLUE | BACKGROUND_INTENSITY}
    };

    wchar_t birdRising[7][17] = {
    {' ',' ',' ',' ',' ',' ',' ',' ',wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char1),' ',' ',' '},
    {' ',' ',' ',' ',' ',wchar_t(char1),wchar_t(char3),wchar_t(char3),' ',' ',wchar_t(char1),wchar_t(char3),' ',' ',wchar_t(char3),wchar_t(char1),' '},
    {' ',' ',wchar_t(char1),wchar_t(char3),wchar_t(char3),wchar_t(char3),wchar_t(char3),wchar_t(char1),' ',' ',wchar_t(char2),' ',' ',' ',wchar_t(char2),' ',wchar_t(char2)},
    {wchar_t(char1),wchar_t(char3),wchar_t(char3),' ',' ',' ',' ',wchar_t(char1),wchar_t(char2),' ',' ',wchar_t(char3),wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char3)},
    {' ',wchar_t(char2),wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char3),wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char3),wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char3)},
    {' ',' ',wchar_t(char3),wchar_t(char3),wchar_t(char1),wchar_t(char1),' ',' ',' ',' ',wchar_t(char3),wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char1),wchar_t(char3),' '},
    {' ',' ',' ',' ',' ',' ',wchar_t(char3),wchar_t(char3),wchar_t(char3),wchar_t(char3),wchar_t(char3),' ',' ',' ',' ',' ',' '}
    };


    WORD risingColors[7][17] = {
    {B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B },
    { B_B, B_B, B_B, B_B, B_B, B_B, YEL, YEL, YEL, YEL, YEL, WHT, WHT, WHT, WHT, B_B, B_B },
    { B_B, B_B, B_B, WHT, WHT, WHT, WHT, YEL, YEL, YEL, WHT, DWHT, WHT, WHT, B_B, WHT, B_B },
    { B_B, WHT, WHT, WHT, WHT, WHT, WHT, WHT, YEL, YEL, YEL, BLK, DWHT, WHT, WHT, WHT, B_B },
    { B_B, B_B, YEL, YEL, YEL, YEL, YEL, YEL, YEL, YEL, RED, RED, RED, RED, RED, RED, B_B },
    { B_B, B_B, B_B, B_B, DYEL, DYEL, DYEL, DYEL, DYEL, DYEL, DYEL, RED, RED, RED, RED, B_B, B_B },
    { B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B, B_B }
    };

    
    
    

    
    
    

    

};

