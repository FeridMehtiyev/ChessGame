#include "BoardObject.h"

void BoardObject::updateObject(std::unordered_map<std::wstring, std::weak_ptr<Piece>> boardState) {
	clearBoard();

	for (const auto& pair : boardState) {
		if (pair.second.lock()->isPawn()) {
			Piece::color pieceColor = pair.second.lock()->pieceColor;
			if (pieceColor == Piece::color::White) {
				updateSquare(pair.first, Constants::ChessPieces::WHITE_PAWN);
			}
			else {
				updateSquare(pair.first, Constants::ChessPieces::BLACK_PAWN);
			}
		}else if (pair.second.lock()->isRook()) {
			Piece::color pieceColor = pair.second.lock()->pieceColor;
			if (pieceColor == Piece::color::White) {
				updateSquare(pair.first, Constants::ChessPieces::WHITE_ROOK);
			}
			else {
				updateSquare(pair.first, Constants::ChessPieces::BLACK_ROOK);
			}
		}
		else if (pair.second.lock()->isKnight()) {
			Piece::color pieceColor = pair.second.lock()->pieceColor;
			if (pieceColor == Piece::color::White) {
				updateSquare(pair.first, Constants::ChessPieces::WHITE_KNIGHT);
			}
			else {
				updateSquare(pair.first, Constants::ChessPieces::BLACK_KNIGHT);
			}
		}else if (pair.second.lock()->isBishop()) {
			Piece::color pieceColor = pair.second.lock()->pieceColor;
			if (pieceColor == Piece::color::White) {
				updateSquare(pair.first, Constants::ChessPieces::WHITE_BISHOP);
			}
			else {
				updateSquare(pair.first, Constants::ChessPieces::BLACK_BISHOP);
			}
		}else if (pair.second.lock()->isQueen()) {
			Piece::color pieceColor = pair.second.lock()->pieceColor;
			if (pieceColor == Piece::color::White) {
				updateSquare(pair.first, Constants::ChessPieces::WHITE_QUEEN);
			}
			else {
				updateSquare(pair.first, Constants::ChessPieces::BLACK_QUEEN);
			}
		} else if (pair.second.lock()->isKing()) {
			Piece::color pieceColor = pair.second.lock()->pieceColor;
			if (pieceColor == Piece::color::White) {
				updateSquare(pair.first, Constants::ChessPieces::WHITE_KING);
			}
			else {
				updateSquare(pair.first, Constants::ChessPieces::BLACK_KING);
			}
		}
	}
}

void BoardObject::clearBoard() {
	std::wstring rows = L"ABCDEFGH";
	
	for (int i = 1;i <= 8;i++) {
		for (int j = 0;j < rows.length();j++) {
			updateSquare(std::wstring{ rows[j],static_cast<wchar_t>(i + L'0')}, L" ");
		}
	}
}

BoardObject::BoardObject() : SceneObject(Constants::BOARD_OFFSET_X, Constants::BOARD_OFFSET_Y, Constants::BOARD_WIDTH, Constants::BOARD_HEIGHT)
{
	objectBuffer.clear();
	firstRow();
	for (int i = 7; i > 1; i--)
	{
		numberedRows(i);
	}
	lastRow();
	characterRows();
	mapBoardCoordinates();
	Logger::log(L"BoardObject created and initialized.");
}

BoardObject::~BoardObject() {
	Logger::log(L"BoardObject destroyed.");
}

bool BoardObject::updateSquare(const std::wstring& square, const std::wstring& piece) {
	if (piece.length() != 1)
	{
		Logger::logError(L"Invalid piece representation: " + piece + L". Expected a single character.");
		return false;
	}
	if (square.length() != 2)
	{
		Logger::logError(L"Invalid square representation: " + square + L". Expected format like 'E4'.");
		return false;
	}

	auto it = boardCoordinates.find(square);
	if (it != boardCoordinates.end()) {
		int x = it->second.second;
		int y = it->second.first;
		objectBuffer[y][x] = piece[0];
		Logger::log(L"Square " + square + L" updated with piece: " + piece + L".");
		return true;
	}
	Logger::logError(L"Failed to update square " + square + L": square not found.");
	return false;
}




void BoardObject::mapBoardCoordinates() {
	std::wstring columns = L"ABCDEFGH";
	int columnIndex = 0, rowIndex = 8;
	for (int i = 0;i < objectBuffer.size();i++) {
		for(int j = 0; j < objectBuffer[i].length(); j++)
		{
			if (objectBuffer[i][j] == L'X')
			{
				std::wstring key = columns[columnIndex] + std::to_wstring(rowIndex);
				boardCoordinates.insert({ key, {i, j} });
				columnIndex++;
				if (columnIndex >= columns.length())
				{
					columnIndex = 0;
					rowIndex--;
				}
				if (rowIndex <= 0) break;
			}
		}
	}
	Logger::log(L"Board coordinates mapped. Total squares mapped: " + std::to_wstring(boardCoordinates.size()) + L".");
}

void BoardObject::firstRow() {
	std::wstring temp1{};
	temp1 = L"   ┌───┬───┬───┬───┬───┬───┬───┬───┐";
	objectBuffer.push_back(temp1);
	temp1 = L" 8 │ X │ X │ X │ X │ X │ X │ X │ X │";
	objectBuffer.push_back(temp1);
	temp1 = L"   ├───┼───┼───┼───┼───┼───┼───┼───┤";
	objectBuffer.push_back(temp1);
}

void BoardObject::numberedRows(const int a) {
	std::wstring temp1{};
	temp1 = L" " + std::to_wstring(a) + L" │ X │ X │ X │ X │ X │ X │ X │ X │";
	objectBuffer.push_back(temp1);
	temp1 = L"   ├───┼───┼───┼───┼───┼───┼───┼───┤";
	objectBuffer.push_back(temp1);
}

void BoardObject::lastRow() {
	std::wstring temp1{};
	temp1 = L" 1 │ X │ X │ X │ X │ X │ X │ X │ X │";
	objectBuffer.push_back(temp1);
	temp1 = L"   └───┴───┴───┴───┴───┴───┴───┴───┘";
	objectBuffer.push_back(temp1);
}

void BoardObject::characterRows() {
	std::wstring temp1{};
	temp1 = L"   │ A │ B │ C │ D │ E │ F │ G │ H │";
	objectBuffer.push_back(temp1);
}