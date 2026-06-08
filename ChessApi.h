#pragma once

#include <windows.h>

#include "json.hpp"
#include "Piece.h"
#include <unordered_map>
#include <string>
#include <cmath>
#include <memory>
#include "Logger.h"

using json = nlohmann::json;

enum class Difficulty {
	Easy, Normal, Hard, Impossible
};

class ChessApi {
public:
	ChessApi() = delete;
	ChessApi(Difficulty difficulty, Piece::color botColor);

	void sendRequest(const std::unordered_map<std::wstring, std::weak_ptr<Piece>>& boardState, const std::wstring& lastMove, bool isWhiteTurn);

	std::wstring getBotMove();
	float getCurrentPercentage();

	bool getIsPromoted() const;
	wchar_t getPromotedPiece() const;
private:
	std::string changeToFEN(const std::unordered_map<std::wstring, std::weak_ptr<Piece>>& boardState, const std::wstring& lastMove, bool isWhiteTurn);

	std::wstring currentBotMove;
	float currentPercentage;

	bool isPromoted;
	wchar_t promotedPiece;

	Difficulty gameDifficulty;
	Piece::color botColor;
};