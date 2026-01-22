/*
FINAL PROJECT: Flappy Bird
Programmer: Braxton 

Assumptions: make sure you have all the files in the project
also RUN THIS CODE IN VISUAL STUDIO. Code::Blocks does not like the screen buffer code :(


*/


#include <iostream>
#include <Windows.h>
#include <conio.h>
#include <string>
#include "bird.h"




using namespace std;
void playGameLoop(Bird myBird);

int main()
{
    srand(time(NULL));  //Use this to get truly random numbers using
    //the current system time
    Bird myBird;
    Bird tower;
    bool gameStart = false;
    // Create Screen Buffer
    SetConsoleActiveScreenBuffer(myBird.hConsole);
    
    
    int counter = 0;
    bool exitFull = false;
    myBird.clearScreen();   
    
    
    while (!exitFull) {
        myBird.setPlayerX(25);
        myBird.printBird();
        myBird.setPlayerX(145);
        myBird.printBirdRising();
        myBird.printTitle();
        myBird.printWordsToScreen(51/2 * 209 + 209*3 +209/2 - 21, "Press 1 to Play", 144);
        myBird.printWordsToScreen(51 / 2 * 209 + 209*4 +209 / 2 - 21, "Press 2 for Rules", 144);
        myBird.printWordsToScreen(51 / 2 * 209 + 209*5 + 209/2 -21, "Press 0 to Exit", 144);
        if (_kbhit()) {
            char ch = _getch();
            if (ch == '1') {
            myBird.clearScreen();
            myBird.setPlayerX(20);
            playGameLoop(myBird);
            }
            if (ch == '0') {
                exitFull = true;
            }
            if (ch == '2') {
                myBird.clearScreen();
                myBird.printWordsToScreen(51 / 2 * 209 + 209 / 2 - 10, "1) Press Spacebar to Jump", 144);
                myBird.printWordsToScreen(51 / 2 * 209 + 209 + 209 / 2 - 10, "2) Dont hit the ground or the green towers", 144);
                myBird.printWordsToScreen(51 / 2 * 209 + 209 + 209 + 209 / 2 - 10, "3) Have Fun", 144);
                Sleep(5000);
                myBird.clearScreen();
            }
        }
            
            
        }
    }
    


void playGameLoop(Bird myBird) {
    int counter = 0;
    int gameStart = false;
    int gameSpeed = 50;
    int errorCheck = 0;
	int velocity = 0;

    while (!myBird.getExit()) {
        if (!gameStart) {
        myBird.printWordsToScreen( (209/2) * (51/2), "Press any key to begin", 144);
        myBird.printWordsToScreen((209 / 2) * (51 / 2) + 209*3, "This is a new version 2", 144);
        myBird.printBird();
        }
        
         if (_kbhit() && !gameStart) {
            gameStart = true;
            myBird.clearScreen();
            myBird.initalize();
            myBird.printBird();
            myBird.printTower(0);
        }

        if (gameStart) {
            if(myBird.getPoints() != errorCheck && gameSpeed!= 2)
            gameSpeed--;
            errorCheck = myBird.getPoints();
        myBird.printWordsToScreen(5, "Points: ", 144);
        myBird.printWordsToScreen(13, to_string(myBird.getPoints()), 144);

                counter++;
            if (_kbhit()) {
                char ch = _getch();
                if (ch == ' ') {
                    myBird.jump();
                }
            }
           
                Sleep(gameSpeed);
                myBird.clearBird();
               
                myBird.applyPhysics();
                
                if(myBird.getvelocity() > 0)
                myBird.printBird();

                else
                myBird.printBirdRising();

                myBird.clearTowerParcel(0);
                myBird.addTowerX(0);
                myBird.printTower(0);

                
                if (counter > 50 ) {
                    myBird.clearTowerParcel(1);
                    myBird.addTowerX(1);
                    myBird.printTower(1);
                }
                if (counter > 100) {
                    myBird.clearTowerParcel(2);
                    myBird.addTowerX(2);
                    myBird.printTower(2);
                }
                    
            
            if (myBird.checkCollision() || myBird.getPlayerY() > 40) {
                myBird.setExitt(true);
                myBird.printWordsToScreen((209 / 2) * (51 / 2), "YOU DIED", 212);
                myBird.printWordsToScreen((209 / 2) * (51 / 2) + 209, "Points: ", 212);
                myBird.printWordsToScreen((209 / 2) * (51 / 2) + 209 + 13, to_string(myBird.getPoints()), 144);
                Sleep(4000);
            }
            myBird.output();
        }
    }
}

