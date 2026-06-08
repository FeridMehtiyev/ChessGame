#include "ChessApi.h"
#include <windows.h>
#include <sstream>

ChessApi::ChessApi(Difficulty difficulty, Piece::color color) {
    this->gameDifficulty = difficulty;
    this->botColor = color;
    this->currentPercentage = 50.0f;
    this->currentBotMove = L"";
    this->isPromoted = false;
    this->promotedPiece = L'Q';
}

void ChessApi::sendRequest(const std::unordered_map<std::wstring, std::weak_ptr<Piece>>& boardState, const std::wstring& lastMove, bool isWhiteTurn) {
    std::string fen = changeToFEN(boardState, lastMove, isWhiteTurn);

    std::wstring wFen(fen.begin(), fen.end());
    Logger::log(L"FEN CREATED: " + wFen);

    int depth = 5;
    switch (gameDifficulty) {
    case Difficulty::Easy:       depth = 1;  break;
    case Difficulty::Normal:     depth = 5;  break;
    case Difficulty::Hard:       depth = 10; break;
    case Difficulty::Impossible: depth = 15; break;
    }

    HANDLE hStdInRd = NULL, hStdInWr = NULL;
    HANDLE hStdOutRd = NULL, hStdOutWr = NULL;

    SECURITY_ATTRIBUTES saAttr;
    saAttr.nLength = sizeof(SECURITY_ATTRIBUTES);
    saAttr.bInheritHandle = TRUE;
    saAttr.lpSecurityDescriptor = NULL;

    CreatePipe(&hStdOutRd, &hStdOutWr, &saAttr, 0);
    SetHandleInformation(hStdOutRd, HANDLE_FLAG_INHERIT, 0);

    CreatePipe(&hStdInRd, &hStdInWr, &saAttr, 0);
    SetHandleInformation(hStdInWr, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOA siStartInfo;
    ZeroMemory(&siStartInfo, sizeof(STARTUPINFO));
    siStartInfo.cb = sizeof(STARTUPINFO);
    siStartInfo.hStdError = hStdOutWr;
    siStartInfo.hStdOutput = hStdOutWr;
    siStartInfo.hStdInput = hStdInRd;
    siStartInfo.dwFlags |= STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    siStartInfo.wShowWindow = SW_HIDE;

    PROCESS_INFORMATION piProcInfo;
    ZeroMemory(&piProcInfo, sizeof(PROCESS_INFORMATION));

    char myExePath[MAX_PATH];
    GetModuleFileNameA(NULL, myExePath, MAX_PATH);
    std::string pathStr(myExePath);
    size_t lastSlash = pathStr.find_last_of("\\/");
    std::string dirPath = pathStr.substr(0, lastSlash);

    // Use a macro to pick the right filename
#ifdef _WIN32
    std::string stockfishName = "\\stockfish.exe";
    std::string stockfishPath = "\"" + dirPath + stockfishName + "\"";
#else
    std::string stockfishName = "/stockfish";
    std::string stockfishPath = dirPath + stockfishName;
#endif


    if (!CreateProcessA(NULL, (LPSTR)stockfishPath.c_str(), NULL, NULL, TRUE, 0, NULL, NULL, &siStartInfo, &piProcInfo)) {
        Logger::logError(L"Failed to start stockfish.exe. Make sure it is in the same folder as your executable!");
        currentBotMove = L"";
        return;
    }

    std::string commands = "position fen " + fen + "\ngo depth " + std::to_string(depth) + "\n";
    DWORD dwWritten;
    WriteFile(hStdInWr, commands.c_str(), commands.length(), &dwWritten, NULL);

    std::string output = "";
    char chBuf[1024];
    DWORD dwRead;

    while (ReadFile(hStdOutRd, chBuf, sizeof(chBuf) - 1, &dwRead, NULL) && dwRead != 0) {
        chBuf[dwRead] = '\0';
        output += chBuf;
        if (output.find("bestmove") != std::string::npos) {
            break;
        }
    }

    std::string quitCmd = "quit\n";
    WriteFile(hStdInWr, quitCmd.c_str(), quitCmd.length(), &dwWritten, NULL);

    CloseHandle(piProcInfo.hProcess);
    CloseHandle(piProcInfo.hThread);
    CloseHandle(hStdOutWr);
    CloseHandle(hStdOutRd);
    CloseHandle(hStdInWr);
    CloseHandle(hStdInRd);

    size_t bestMovePos = output.find("bestmove ");
    if (bestMovePos != std::string::npos) {
        std::string moveStr = output.substr(bestMovePos + 9, 5);
        std::string rawMove = "";
        for (char c : moveStr) {
            if (c == ' ' || c == '\r' || c == '\n') break;
            rawMove += c;
        }

        currentBotMove = L"";
        isPromoted = false;
        for (int i = 0; i < 4 && i < rawMove.length(); i++) {
            currentBotMove += std::toupper(rawMove[i]);
        }
        if (rawMove.length() == 5) {
            isPromoted = true;
            promotedPiece = std::toupper(rawMove[4]);
        }

        std::wstring logMove(currentBotMove.begin(), currentBotMove.end());
        Logger::log(L"Parsed Bot Move: " + logMove);
    }
    else {
        currentBotMove = L"";
    }

    size_t scorePos = output.rfind("score cp ", bestMovePos);
    if (scorePos != std::string::npos) {
        int cp = std::stoi(output.substr(scorePos + 9));


        if (!isWhiteTurn) cp = -cp;


        float chance = 50.0f + (cp / 20.0f);
        if (chance > 100.0f) chance = 100.0f;
        if (chance < 0.0f) chance = 0.0f;

        currentPercentage = chance;
    }
    else if (output.rfind("score mate ", bestMovePos) != std::string::npos) {
        // Forced checkmate detected
        size_t matePos = output.rfind("score mate ", bestMovePos);
        int mate = std::stoi(output.substr(matePos + 11));
        if (!isWhiteTurn) mate = -mate;

        currentPercentage = (mate > 0) ? 100.0f : 0.0f;
    }
}

bool ChessApi::getIsPromoted() const { return isPromoted; }
wchar_t ChessApi::getPromotedPiece() const { return promotedPiece; }

std::wstring ChessApi::getBotMove() {
    return currentBotMove;
}
float ChessApi::getCurrentPercentage() {
    return currentPercentage;
}

std::string ChessApi::changeToFEN(const std::unordered_map<std::wstring, std::weak_ptr<Piece>>& boardState, const std::wstring& lastMove, bool isWhiteTurn) {
    std::string fen = "";

    for (int rank = 8; rank >= 1; --rank) {
        int emptyCount = 0;

        for (char file = 'A'; file <= 'H'; ++file) {
            std::wstring pos = { (wchar_t)file, (wchar_t)(rank + '0') };

            if (boardState.contains(pos) && !boardState.at(pos).expired()) {
                if (emptyCount > 0) {
                    fen += std::to_string(emptyCount);
                    emptyCount = 0;
                }

                auto piece = boardState.at(pos).lock();
                char pChar = 'P';

                if (piece->isPawn()) pChar = 'P';
                else if (piece->isKnight()) pChar = 'N';
                else if (piece->isBishop()) pChar = 'B';
                else if (piece->isRook()) pChar = 'R';
                else if (piece->isQueen()) pChar = 'Q';
                else if (piece->isKing()) pChar = 'K';

                if (piece->pieceColor == Piece::color::Black) {
                    pChar = std::tolower(pChar);
                }

                fen += pChar;
            }
            else {
                emptyCount++;
            }
        }

        if (emptyCount > 0) fen += std::to_string(emptyCount);

        if (rank > 1) fen += "/";
    }

    fen += (isWhiteTurn) ? " w " : " b ";

    std::string castling = "";

    if (boardState.contains(L"E1") && boardState.at(L"E1").lock()->isKing() && !boardState.at(L"E1").lock()->hasMoved) {
        if (boardState.contains(L"H1") && boardState.at(L"H1").lock()->isRook() && !boardState.at(L"H1").lock()->hasMoved) castling += "K";
        if (boardState.contains(L"A1") && boardState.at(L"A1").lock()->isRook() && !boardState.at(L"A1").lock()->hasMoved) castling += "Q";
    }
    if (boardState.contains(L"E8") && boardState.at(L"E8").lock()->isKing() && !boardState.at(L"E8").lock()->hasMoved) {
        if (boardState.contains(L"H8") && boardState.at(L"H8").lock()->isRook() && !boardState.at(L"H8").lock()->hasMoved) castling += "k";
        if (boardState.contains(L"A8") && boardState.at(L"A8").lock()->isRook() && !boardState.at(L"A8").lock()->hasMoved) castling += "q";
    }

    if (castling.empty()) castling = "-";
    fen += castling + " ";

    std::string enPassant = "-";

    if (!lastMove.empty()) {
        wchar_t startFile = lastMove[0];
        wchar_t startRank = lastMove[1];
        wchar_t endFile = lastMove[2];
        wchar_t endRank = lastMove[3];

        if (boardState.contains(std::wstring{ endFile, endRank }) &&
            boardState.at(std::wstring{ endFile, endRank }).lock()->isPawn()) {

            if (std::abs(endRank - startRank) == 2) {

                auto movedPawn = boardState.at(std::wstring{ endFile, endRank }).lock();
                Piece::color enemyColor = (movedPawn->pieceColor == Piece::color::White) ? Piece::color::Black : Piece::color::White;

                bool enemyPawnAdjacent = false;

                if (endFile > L'A') {
                    std::wstring leftSquare = { static_cast<wchar_t>(endFile - 1), endRank };
                    if (boardState.contains(leftSquare)) {
                        auto adjPiece = boardState.at(leftSquare).lock();
                        if (adjPiece->isPawn() && adjPiece->pieceColor == enemyColor) {
                            enemyPawnAdjacent = true;
                        }
                    }
                }

                if (endFile < L'H') {
                    std::wstring rightSquare = { static_cast<wchar_t>(endFile + 1), endRank };
                    if (boardState.contains(rightSquare)) {
                        auto adjPiece = boardState.at(rightSquare).lock();
                        if (adjPiece->isPawn() && adjPiece->pieceColor == enemyColor) {
                            enemyPawnAdjacent = true;
                        }
                    }
                }

                if (enemyPawnAdjacent) {
                    char targetFile = std::tolower(startFile);
                    char targetRank = (startRank == L'2') ? '3' : '6';

                    enPassant = "";
                    enPassant += targetFile;
                    enPassant += targetRank;
                }
            }
        }
    }

    fen += enPassant + " ";
    fen += "0 ";
    fen += "1";

    return fen;
}