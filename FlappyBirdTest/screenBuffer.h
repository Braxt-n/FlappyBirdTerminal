#pragma once
#include <Windows.h>
#include <string>
class screenBuffer
{
public:
	const int nScreenWidth = 209; // Console Screen Size X (columns)
	const int nScreenHeight = 51; // Console Screen Size Y (rows)
    wchar_t* screen = new wchar_t[nScreenHeight * nScreenWidth];
    
    HANDLE hConsole = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
    DWORD dwBytesWritten = 0;
    WORD colours[209*51];
    void printWordsToScreen(int placeToPrint, std::string text, int colourChoice);
    void clearScreen();
    void initalize();
    
};

