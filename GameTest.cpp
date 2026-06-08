#include "Game.h"
#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>

// -------------------------------------------------------
// File-local helpers
// -------------------------------------------------------

static std::string trimLine(std::string s)
{
    if (!s.empty() && s.back() == '\r') s.pop_back();
    size_t start = s.find_first_not_of(" \t");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t");
    return s.substr(start, end - start + 1);
}

/**
 * Convert a move string from the test file to engine format.
 *
 * Normal moves:  "e2e4"  -> L"E2E4"
 * With promo:    "e7e8q" -> L"E7E8Q"  (5 chars kept; caller strips char 5)
 * Castling:      "O-O"   -> L"E1G1" / L"E8G8"
 *                "O-O-O" -> L"E1C1" / L"E8C8"
 *   (0-0 / 0-0-0 also accepted)
 */
static std::wstring toEngineMove(const std::string& raw, bool isWhiteTurn)
{
    std::string up = raw;
    std::transform(up.begin(), up.end(), up.begin(), ::toupper);
    std::replace(up.begin(), up.end(), '0', 'O');

    if (up == "O-O-O") return isWhiteTurn ? L"E1C1" : L"E8C8";
    if (up == "O-O")   return isWhiteTurn ? L"E1G1" : L"E8G8";

    return std::wstring(up.begin(), up.end());
}

static std::string wToNarrow(const std::wstring& ws)
{
    return std::string(ws.begin(), ws.end());
}

/**
 * Map a single promotion-piece character (Q/N/B/R, case-insensitive)
 * to the engine enum.  Defaults to QUEEN for anything unrecognised.
 */
static ChessEngine::ChessPiece parsePromoPiece(char c)
{
    switch (std::toupper(c)) {
    case 'N': return ChessEngine::KNIGHT;
    case 'B': return ChessEngine::BISHOP;
    case 'R': return ChessEngine::ROOK;
    default:  return ChessEngine::QUEEN;
    }
}

// -------------------------------------------------------
// getBoardInCanonical
// Defined here so Game.cpp (Windows-only) is excluded from
// the Linux/test build entirely.
// Spec order: a1, b1, h1, a2, h8  (rank outer, file inner)
// -------------------------------------------------------
std::wstring ChessGame::getBoardInCanonical(
    std::unordered_map<std::wstring, std::weak_ptr<Piece>> boardState)
{
    std::wstring output;
    for (int rank = 1; rank <= 8; rank++) {
        for (wchar_t file = L'A'; file <= L'H'; file++) {
            std::wstring pos = { file, (wchar_t)(L'0' + rank) };
            if (boardState.count(pos) && !boardState.at(pos).expired()) {
                auto piece = boardState.at(pos).lock();
                output += (piece->pieceColor == Piece::color::White) ? L"w" : L"b";
                if (piece->isPawn())   output += L"P";
                else if (piece->isKnight()) output += L"N";
                else if (piece->isBishop()) output += L"B";
                else if (piece->isRook())   output += L"R";
                else if (piece->isQueen())  output += L"Q";
                else if (piece->isKing())   output += L"K";
            }
            output += L",";
        }
    }
    return output;
}

// -------------------------------------------------------
// forceTestMode / getGameResultString
// -------------------------------------------------------
void ChessGame::forceTestMode() { isTestMode = true; }

std::wstring ChessGame::getGameResultString() const { return gameResult; }

// -------------------------------------------------------
// RunTestMode -- headless game loop, no Windows APIs
// -------------------------------------------------------
void ChessGame::RunTestMode()
{
    chessEngine = std::make_shared<ChessEngine>(GameType::Standard);
    chessEngine->initializeEngine();
    gameResult = L"?-?";

    std::string line;
    while (std::getline(std::cin, line))
    {
        line = trimLine(line);
        if (line.empty() || line[0] == '#') continue;

        // ---- Special commands ----
        if (line == "/quit") { gameResult = L"?-?";       break; }
        if (line == "/draw") { gameResult = L"1/2-1/2";   break; }
        if (line == "/resign") {
            gameResult = chessEngine->whosTurn ? L"0-1" : L"1-0";
            break;
        }

        bool whiteMoving = chessEngine->whosTurn;
        std::wstring engineMove = toEngineMove(line, whiteMoving);

        // ---- Promotion piece encoded as 5th char (e.g. "e7e8q") ----
        // Strip it before passing to the engine; remember it for later.
        char promoCharFromMove = 0;
        if (engineMove.length() == 5) {
            promoCharFromMove = (char)engineMove[4];
            engineMove = engineMove.substr(0, 4);
        }

        int res = chessEngine->movePiece(engineMove);
        if (res == 0) continue;   // illegal -- engine state unchanged

        // ---- Pawn promotion ----
        if (res == 2) {
            ChessEngine::ChessPiece promoteTo = ChessEngine::QUEEN;

            if (promoCharFromMove != 0) {
                // Piece was part of the move string ("e7e8q" style)
                promoteTo = parsePromoPiece(promoCharFromMove);
            }
            else {
                // Piece is on the NEXT line of the test file ("e7e8" then "q")
                std::string pieceLine;
                if (std::getline(std::cin, pieceLine)) {
                    pieceLine = trimLine(pieceLine);
                    if (!pieceLine.empty())
                        promoteTo = parsePromoPiece(pieceLine[0]);
                }
            }

            std::wstring dest = { engineMove[2], engineMove[3] };
            chessEngine->promotePawn(dest, promoteTo);
        }

        // ---- Check game-ending conditions ----
        Piece::color opponentColor =
            whiteMoving ? Piece::color::Black : Piece::color::White;

        int status = chessEngine->checkGameStatus(opponentColor);
        if (status == -1) {
            gameResult = whiteMoving ? L"1-0" : L"0-1";
            break;
        }
        if (status == 2) {
            gameResult = L"1/2-1/2";
            break;
        }
    }

    // ---- Print the required final line: <position> <result> ----
    std::wstring wcanonical = getBoardInCanonical(chessEngine->getBoardState());
    std::cout << wToNarrow(wcanonical) << " " << wToNarrow(gameResult) << std::endl;
}