#include "PieceClassObjects.h"

/*


8                  
7 p                
6                   
5                 
4       k         
3                
2 p              
1     k         x
  a b c d e f g h

*/

Piece::Piece(color pieceColor, const std::wstring& currentPosition) {
	this->pieceColor = pieceColor;
	this->currentPosition = currentPosition;
	this->hasMoved = false;
}
void Piece::setCurrentPosition(const std::wstring& newPosition)
{
	std::wstring oldPosition = currentPosition;
	currentPosition = newPosition;
	if (!checkPositionValidity()) {
		currentPosition = oldPosition;
	}
}
bool Piece::checkPositionValidity() const
{
	if (currentPosition.length() != 2)
		return false;
	wchar_t file = currentPosition[0];
	wchar_t rank = currentPosition[1];
	if (file < L'A' || file > L'H')
		return false;
	if (rank < L'1' || rank > L'8')
		return false;
	return true;
}
std::wstring Piece::getCurrentPosition() const
{
	return currentPosition;
}

//PAWN
std::vector<std::wstring> Pawn::possibleMoves()
{
	std::vector<std::wstring> moves{};

	if (!checkPositionValidity()) return moves;

	int columnIndex = currentPosition[1] - L'0';

	if (pieceColor == color::White) {
		if (columnIndex == 2 && !hasMoved) moves.push_back(std::wstring{ currentPosition[0], L'4' });
		if (columnIndex < 8) {
			moves.push_back(currentPosition[0] + std::to_wstring(columnIndex + 1));
			if (currentPosition[0] != L'A') moves.push_back(static_cast<wchar_t>(currentPosition[0] - 1) + std::to_wstring(columnIndex + 1));
			if (currentPosition[0] != L'H') moves.push_back(static_cast<wchar_t>(currentPosition[0] + 1) + std::to_wstring(columnIndex + 1));
		}
	}
	else {
		if (columnIndex == 7 && !hasMoved) moves.push_back(std::wstring{ currentPosition[0], L'5' });
		if (columnIndex > 1) {
			moves.push_back(currentPosition[0] + std::to_wstring(columnIndex - 1));
			if (currentPosition[0] != L'A') moves.push_back(static_cast<wchar_t>(currentPosition[0] - 1) + std::to_wstring(columnIndex - 1));
			if (currentPosition[0] != L'H') moves.push_back(static_cast<wchar_t>(currentPosition[0] + 1) + std::to_wstring(columnIndex - 1));
		}
	}

	auto enPassantMoves = canEnPassant();
	for (size_t i = 0; i < enPassantMoves.size(); i++)
	{
		moves.push_back(enPassantMoves[i]);
	}

	return moves;
}
void Pawn::setCurrentPosition(const std::wstring& newPosition)
{
	std::wstring oldPosition = currentPosition;
	currentPosition = newPosition;
	if (!checkPositionValidity()) {
		currentPosition = oldPosition;
		return;
	}
	hasMoved = true;
}
std::vector<std::wstring> Pawn::canEnPassant() const
{
	std::vector<std::wstring> moves{};
	if (!checkPositionValidity()) return moves;

	if (pieceColor == color::White) {
		if (currentPosition[1] != L'5') return moves;
		if (currentPosition[0] != L'A') moves.push_back({ static_cast<wchar_t>(currentPosition[0] - 1), static_cast<wchar_t>(currentPosition[1] + 1) });
		if (currentPosition[0] != L'H') moves.push_back({ static_cast<wchar_t>(currentPosition[0] + 1), static_cast<wchar_t>(currentPosition[1] + 1) });
	}
	else {
		if (currentPosition[1] != L'4') return moves;
		if (currentPosition[0] != L'A') moves.push_back({ static_cast<wchar_t>(currentPosition[0] - 1), static_cast<wchar_t>(currentPosition[1] - 1) });
		if (currentPosition[0] != L'H') moves.push_back({ static_cast<wchar_t>(currentPosition[0] + 1), static_cast<wchar_t>(currentPosition[1] - 1) });
	}

	return moves;
}

//ROOK
std::vector<std::wstring> Rook::possibleMoves()
{
	std::vector<std::wstring> moves{};
	if (!checkPositionValidity()) return moves;
	for (wchar_t file = L'A'; file <= L'H'; file++) {
		if (file != currentPosition[0]) {
			moves.push_back(std::wstring{ file, currentPosition[1] });
		}
	}
	for (wchar_t rank = L'1'; rank <= L'8'; rank++) {
		if (rank != currentPosition[1]) {
			moves.push_back(std::wstring{ currentPosition[0], rank });
		}
	}
	return moves;
}
void Rook::setCurrentPosition(const std::wstring& newPosition)
{
	std::wstring oldPosition = currentPosition;
	currentPosition = newPosition;
	if (!checkPositionValidity()) {
		currentPosition = oldPosition;
		return;
	}
	hasMoved = true;
}

//KNIGHT
std::vector<std::wstring> Knight::possibleMoves()
{
	std::vector<std::wstring> moves{};
	if (!checkPositionValidity()) return moves;
	std::vector<std::wstring> potentialMoves;
	int columnIndex = currentPosition[1] - L'0';

	potentialMoves.push_back(static_cast<wchar_t>(currentPosition[0] - 1) + std::to_wstring(columnIndex + 2));
	potentialMoves.push_back(static_cast<wchar_t>(currentPosition[0] + 1) + std::to_wstring(columnIndex + 2));
	potentialMoves.push_back(static_cast<wchar_t>(currentPosition[0] - 1) + std::to_wstring(columnIndex - 2));
	potentialMoves.push_back(static_cast<wchar_t>(currentPosition[0] + 1) + std::to_wstring(columnIndex - 2));
	potentialMoves.push_back(static_cast<wchar_t>(currentPosition[0] - 2) + std::to_wstring(columnIndex + 1));
	potentialMoves.push_back(static_cast<wchar_t>(currentPosition[0] + 2) + std::to_wstring(columnIndex + 1));
	potentialMoves.push_back(static_cast<wchar_t>(currentPosition[0] - 2) + std::to_wstring(columnIndex - 1));
	potentialMoves.push_back(static_cast<wchar_t>(currentPosition[0] + 2) + std::to_wstring(columnIndex - 1));

	for (size_t i = 0; i < potentialMoves.size(); i++)
	{
		std::wstring move = potentialMoves[i];
		if (move.length() != 2) continue;
		wchar_t file = move[0];
		wchar_t rank = move[1];
		if (file < L'A' || file > L'H') continue;
		if (rank < L'1' || rank > L'8') continue;
		moves.push_back(move);
	}
	return moves;
}

//BISHOP
std::vector<std::wstring> Bishop::possibleMoves()
{
	std::vector<std::wstring> moves{};
	if (!checkPositionValidity()) return moves;
	
	for (wchar_t file = currentPosition[0]+1, rank = currentPosition[1]+1;file <= L'H' && rank <= L'8'; file++, rank++) {
		moves.push_back(std::wstring{ file, rank });
	}
	for (wchar_t file = currentPosition[0] + 1, rank = currentPosition[1] - 1; file <= L'H' && rank >= L'1'; file++, rank--) {
		moves.push_back(std::wstring{ file, rank });
	}
	for (wchar_t file = currentPosition[0] - 1, rank = currentPosition[1] + 1; file >= L'A' && rank <= L'8'; file--, rank++) {
		moves.push_back(std::wstring{ file, rank });
	}
	for (wchar_t file = currentPosition[0] - 1, rank = currentPosition[1] - 1; file >= L'A' && rank >= L'1'; file--, rank--) {
		moves.push_back(std::wstring{ file, rank });
	}
	return moves;
}

//QUEEN
std::vector<std::wstring> Queen::possibleMoves()
{
	std::vector<std::wstring> moves{};
	if (!checkPositionValidity()) return moves;
	for (wchar_t file = L'A'; file <= L'H'; file++) {
		if (file != currentPosition[0]) {
			moves.push_back(std::wstring{ file, currentPosition[1] });
		}
	}
	for (wchar_t rank = L'1'; rank <= L'8'; rank++) {
		if (rank != currentPosition[1]) {
			moves.push_back(std::wstring{ currentPosition[0], rank });
		}
	}
	for (wchar_t file = currentPosition[0] + 1, rank = currentPosition[1] + 1; file <= L'H' && rank <= L'8'; file++, rank++) {
		moves.push_back(std::wstring{ file, rank });
	}
	for (wchar_t file = currentPosition[0] + 1, rank = currentPosition[1] - 1; file <= L'H' && rank >= L'1'; file++, rank--) {
		moves.push_back(std::wstring{ file, rank });
	}
	for (wchar_t file = currentPosition[0] - 1, rank = currentPosition[1] + 1; file >= L'A' && rank <= L'8'; file--, rank++) {
		moves.push_back(std::wstring{ file, rank });
	}
	for (wchar_t file = currentPosition[0] - 1, rank = currentPosition[1] - 1; file >= L'A' && rank >= L'1'; file--, rank--) {
		moves.push_back(std::wstring{ file, rank });
	}
	return moves;
}

//KING
void King::setCurrentPosition(const std::wstring& newPosition)
{
	std::wstring oldPosition = currentPosition;
	currentPosition = newPosition;
	if (!checkPositionValidity()) {
		currentPosition = oldPosition;
		return;
	}
	hasMoved = true;
}
std::vector<std::wstring> King::possibleMoves()
{
	std::vector<std::wstring> moves{};
	if (!checkPositionValidity()) return moves;
	for (wchar_t file = currentPosition[0] - 1; file <= currentPosition[0] + 1; file++) {
		for (wchar_t rank = currentPosition[1] - 1; rank <= currentPosition[1] + 1; rank++) {
			if (file < L'A' || file > L'H') continue;
			if (rank < L'1' || rank > L'8') continue;
			if (file == currentPosition[0] && rank == currentPosition[1]) continue;
			moves.push_back(std::wstring{ file, rank });
		}
	}
	return moves;
}