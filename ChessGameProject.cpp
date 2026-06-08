#include "Game.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[])
{
    bool isLegacyRestart = false;
    bool isTestMode = false;

    for (int i = 1; i < argc; ++i) {
        std::string arg(argv[i]);
        if (arg == "--legacy") isLegacyRestart = true;
        if (arg == "--test")   isTestMode = true;
    }

#ifdef _WIN32
    // ==========================================
    // WINDOWS BUILD: Full Game & UI
    // ==========================================
    if (isTestMode) {
        ChessGame game;
        game.RunTestMode();
        return 0;
    }

    bool useGraphics = false;

    if (isLegacyRestart) {
        useGraphics = false;
    }
    else {
        std::cout << "====================================\n";
        std::cout << "Press [1] for Legacy Terminal Mode\n";
        std::cout << "Press [2] for HD Graphics Mode\n";
        std::cout << "Choice: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore(10000, '\n');

        useGraphics = (choice == 2);
    }

    ChessGame game;
    game.initializeGame(argc, argv, useGraphics);
    game.gameSelection();
    game.RunGame();
    game.DestroyGame();

#else
    // ==========================================
    // LINUX / WSL BUILD: Automated Test Mode ONLY
    // ==========================================
    // Since we excluded Game.cpp, we only run the headless tester!
    ChessGame game;
    game.RunTestMode();
#endif

    return 0;
}