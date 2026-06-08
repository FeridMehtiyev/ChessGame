#pragma once
#include <vector>
#include <string>
#include <unordered_map>

class Piece
{
public:
	enum class color {
		White,
		Black
	};

	Piece() = delete;
	Piece(color pieceColor, const std::wstring& currentPosition);
	virtual ~Piece() = default;
	std::wstring getCurrentPosition() const;
	color pieceColor;

	virtual std::vector<std::wstring> possibleMoves() = 0;

	virtual void setCurrentPosition(const std::wstring& newPosition);

	virtual bool isPawn() const { return false; }
	virtual bool isKnight() const { return false; }
	virtual bool isRook() const { return false; }
	virtual bool isBishop() const { return false; }
	virtual bool isQueen() const { return false; }
	virtual bool isKing() const { return false; }
	bool hasMoved = false;
protected:
	bool checkPositionValidity() const;

	std::wstring currentPosition;
};