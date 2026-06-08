#pragma once

#include "SceneObject.h"
#include "Piece.h"
#include "Constants.h"

class PlayerNameBar : public SceneObject {
public:
	~PlayerNameBar() = default;
	PlayerNameBar() = delete;
	PlayerNameBar(const Piece::color pieceColor);

	void updateCapturedEnemyPieces(const std::unordered_map<std::wstring, std::weak_ptr<Piece>>& boardState, const std::vector<std::shared_ptr<Piece>>& pieces);
private:
	Piece::color pieceColor;
	std::vector<std::weak_ptr<Piece>> capturedEnemyPieces;
};