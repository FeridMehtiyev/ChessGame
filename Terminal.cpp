#include "Terminal.h"

void Terminal::TerminalInit()
{
    _setmode(_fileno(stdout), _O_U16TEXT);
	ChangeTerminalSize(Constants::TERMINAL_WIDTH, Constants::TERMINAL_HEIGHT);
	HideCursor();
	Logger::log(L"Terminal initialized.");
}

void Terminal::EnsureLegacyConsole(int argc, char* argv[])
{
    bool isLegacy = false;
    for (int i = 0; i < argc; ++i) {
        if (std::string(argv[i]) == "--legacy") {
            isLegacy = true;
            break;
        }
    }

    if (!isLegacy) {
        HWND currentWindow = GetConsoleWindow();
        if (currentWindow != NULL) {
            ShowWindow(currentWindow, SW_HIDE);
        }
        char myExePath[MAX_PATH];
        GetModuleFileNameA(NULL, myExePath, MAX_PATH);
        std::string command = "start \"\" conhost.exe \"" + std::string(myExePath) + "\" --legacy";
        system(command.c_str());
        exit(0);
    }
	Logger::log(L"Running in legacy console mode.");
}

void Terminal::ChangeTerminalSize(int widthColumns, int heightRows)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD bufferSize = { (SHORT)widthColumns, (SHORT)heightRows };
    SMALL_RECT windowSize = { 0, 0, (SHORT)(widthColumns - 1), (SHORT)(heightRows - 1) };
    SMALL_RECT minWindow = { 0, 0, 1, 1 };
    SetConsoleWindowInfo(hConsole, TRUE, &minWindow);
    SetConsoleScreenBufferSize(hConsole, bufferSize);
    SetConsoleWindowInfo(hConsole, TRUE, &windowSize);
	Logger::log(L"Terminal size changed to " + std::to_wstring(widthColumns) + L"x" + std::to_wstring(heightRows) + L".");
}

void Terminal::HideCursor()
{
	HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO cursorInfo;
	GetConsoleCursorInfo(out, &cursorInfo);
	cursorInfo.bVisible = false;
	SetConsoleCursorInfo(out, &cursorInfo);
	Logger::log(L"Cursor is hidden.");
}


void Terminal::CursorToPosition(int x, int y)
{
	COORD cordi{};
	cordi.X = x;
	cordi.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cordi);
}