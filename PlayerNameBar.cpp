#include "PlayerNameBar.h"

PlayerNameBar::PlayerNameBar(const Piece::color piececolor) :SceneObject(Constants::PLAYER_B_OFFSET_X,Constants::PLAYER_B_OFFSET_Y,Constants::PLAYER_B_WIDTH,Constants::PLAYER_B_HEIGHT) {
	this->pieceColor = piececolor;

	if (pieceColor == Piece::color::White) {
		this->posXInScene = Constants::PLAYER_W_OFFSET_X;
		this->posYInScene = Constants::PLAYER_W_OFFSET_Y;
		this->objectWidth = Constants::PLAYER_W_WIDTH;
		this->objectHeight = Constants::PLAYER_W_HEIGHT;
	}

	std::wstring playerName = (pieceColor == Piece::color::White ? L"White" + Constants::ChessPieces::WHITE_KING : L"Black" + Constants::ChessPieces::BLACK_KING);
	for (int i = 0;i < playerName.length();i++) {
		objectBuffer[0][i] = playerName[i];
	}

	int j = 0;
	std::wstring temp = L"Captured: ";
	for (;j < temp.length();j++) objectBuffer[1][j] = temp[j];
}

void PlayerNameBar::updateCapturedEnemyPieces(const std::unordered_map<std::wstring, std::weak_ptr<Piece>>& boardState, const std::vector<std::shared_ptr<Piece>>& pieces) {
	capturedEnemyPieces.clear();
	for (const auto& piece : pieces) {
		if (piece->pieceColor != pieceColor) {
			if (!boardState.contains(piece->getCurrentPosition()) || (boardState.contains(piece->getCurrentPosition())) && boardState.at(piece->getCurrentPosition()).lock()!=piece) capturedEnemyPieces.push_back(piece);
		}
	}
	
	int j = 10;

	for (const auto& capturedPiece : capturedEnemyPieces) {
		std::wstring element;
		if (capturedPiece.lock()->isPawn()) element = (pieceColor == Piece::color::White ? Constants::ChessPieces::BLACK_PAWN : Constants::ChessPieces::WHITE_PAWN);
		else if (capturedPiece.lock()->isRook()) element = (pieceColor == Piece::color::White ? Constants::ChessPieces::BLACK_ROOK : Constants::ChessPieces::WHITE_ROOK);
		else if (capturedPiece.lock()->isKnight()) element = (pieceColor == Piece::color::White ? Constants::ChessPieces::BLACK_KNIGHT : Constants::ChessPieces::WHITE_KNIGHT);
		else if (capturedPiece.lock()->isBishop()) element = (pieceColor == Piece::color::White ? Constants::ChessPieces::BLACK_BISHOP : Constants::ChessPieces::WHITE_BISHOP);
		else if (capturedPiece.lock()->isQueen()) element = (pieceColor == Piece::color::White ? Constants::ChessPieces::BLACK_QUEEN : Constants::ChessPieces::WHITE_QUEEN);
		else continue;
		objectBuffer[1][j] = element[0];
		j += 2;
		if (j >= Constants::PLAYER_B_WIDTH) break;
	}
}