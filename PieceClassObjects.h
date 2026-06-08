#pragma once
#include "Piece.h"

class Pawn : public Piece
{
public:
	Pawn(color pieceColor, const std::wstring& currentPosition) : Piece(pieceColor, currentPosition) {}
	std::vector<std::wstring> possibleMoves() override;
	void setCurrentPosition(const std::wstring& newPosition) override;
	bool isPawn() const override { return true; }
private:
	std::vector<std::wstring> canEnPassant() const;
};

class Rook : public Piece
{
public:
	Rook(color pieceColor, const std::wstring& currentPosition) : Piece(pieceColor, currentPosition) {}
	std::vector<std::wstring> possibleMoves() override;
	void setCurrentPosition(const std::wstring& newPosition) override;
	bool isRook() const override { return true; }
};

class Knight : public Piece
{
public:
	Knight(color pieceColor, const std::wstring& currentPosition) : Piece(pieceColor, currentPosition) {}
	std::vector<std::wstring> possibleMoves() override;
	bool isKnight() const override { return true; }
};

class Bishop : public Piece
{
public:
	Bishop(color pieceColor, const std::wstring& currentPosition) : Piece(pieceColor, currentPosition) {}
	std::vector<std::wstring> possibleMoves() override;
	bool isBishop() const override { return true; }
};

class Queen : public Piece
{
public:
	Queen(color pieceColor, const std::wstring& currentPosition) : Piece(pieceColor, currentPosition) {}
	std::vector<std::wstring> possibleMoves() override;
	bool isQueen() const override { return true; }
};

class King : public Piece
{
public:
	King(color pieceColor, const std::wstring& currentPosition) : Piece(pieceColor, currentPosition) {}
	std::vector<std::wstring> possibleMoves() override;
	void setCurrentPosition(const std::wstring& newPosition) override;
	bool isKing() const override { return true; }
};
