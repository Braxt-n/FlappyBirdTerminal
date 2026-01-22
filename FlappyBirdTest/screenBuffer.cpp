#include "screenBuffer.h"
#include <string>
void screenBuffer::clearScreen() {
    for (int i = 0; i < (nScreenWidth * nScreenHeight - 1); i++) {
        screen[i] = ' ';
        colours[i] = BACKGROUND_BLUE | BACKGROUND_INTENSITY | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
        if (i > (nScreenWidth *  47) -1 && i%2 == 0) {
            colours[i] = BACKGROUND_GREEN | BACKGROUND_INTENSITY | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
        }
        else if (i > (nScreenWidth * 47) - 1) {
            colours[i] = BACKGROUND_GREEN  | FOREGROUND_GREEN ;
        }
    }
}
void screenBuffer::printWordsToScreen(int placeToPrint, std::string text, int colourChoice) {
    for (int i = 0; i < text.length(); i++) {

        screen[placeToPrint + i] = text.at(i);
        colours[placeToPrint + i] = colourChoice;
    }
    WriteConsoleOutputAttribute(hConsole, colours, nScreenWidth * nScreenHeight, { 0,0 }, &dwBytesWritten);
    WriteConsoleOutputCharacter(hConsole, screen, nScreenWidth * nScreenHeight, { 0,0 }, &dwBytesWritten);
}
void screenBuffer::initalize() {


    screen[nScreenWidth * nScreenHeight - 1] = '\0';
    COORD bufferSize = { (short)nScreenWidth, (short)nScreenHeight };

    SetConsoleScreenBufferSize(hConsole, bufferSize);

    SMALL_RECT windowSize = { 0 , 0, (short)nScreenWidth - 1, (short)nScreenHeight - 1 };
    SetConsoleWindowInfo(hConsole, TRUE, &windowSize);


}