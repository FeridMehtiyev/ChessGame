#pragma once
#include <string>
#include "Constants.h"
#include <vector>
#include <memory>
#include <random>
#include <typeinfo>
#include <chrono>
#include "Piece.h"
#include "PieceClassObjects.h"
#include "Logger.h"

enum class GameType {
	Standard,
	Chess960
};

class ChessEngine
{
public:

	enum ChessPiece {
		KING, PAWN, BISHOP, KNIGHT, QUEEN, ROOK
	};
	bool whosTurn;
	bool isGameOver;
	std::wstring lastMove;

	ChessEngine() = delete;
	ChessEngine(const GameType& type);

	void initializeEngine();
	int movePiece(const std::wstring& move);

	void promotePawn(const std::wstring& position, const ChessPiece desiredPiece);

	std::unordered_map<std::wstring, std::weak_ptr<Piece>> getBoardState() const;
	std::vector<std::shared_ptr<Piece>> getPieces() const;
	
	int checkGameStatus(Piece::color whichColor);
private:
	bool isMoveValid(const std::wstring& move);

	bool checkTurn(const std::wstring& move);

	bool validateMoveFormat(const std::wstring& move);
	bool validateMoveLogic(const std::wstring& move);
	bool simulateIfWillBeChecked(const std::wstring& move);

	void placePieces();

	int moveCount;
	

	std::vector<std::shared_ptr<Piece>> pieces;
	std::unordered_map<std::wstring, std::weak_ptr<Piece>> boardState;

	GameType gameType;

	bool validateMoveLogicRook(const std::wstring& move);
	bool validateMoveLogicBishop(const std::wstring& move);
	bool validateMoveLogicQueen(const std::wstring& move);
	bool validateMoveLogicPawn(const std::wstring& move);

	bool validateMoveLogicShortCastle(const std::wstring& move);
	bool validateMoveLogicLongCastle(const std::wstring& move);
	bool isChecked(Piece::color whichColor);

	std::weak_ptr<Piece> lastMovedPiece;
};

/*
E2
*/