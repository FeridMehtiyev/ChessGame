#pragma once
#include "SceneObject.h"
#include "Logger.h"
#include "Piece.h"
#include "PieceClassObjects.h"
#include <unordered_map>
#include <memory>

class BoardObject : public SceneObject
{
public:
	~BoardObject();
	BoardObject();

	void updateObject(std::unordered_map<std::wstring, std::weak_ptr<Piece>> boardState);

	bool updateSquare(const std::wstring& square, const std::wstring& piece);
private:
	void clearBoard();

	void firstRow();
	void lastRow();
	void numberedRows(const int a);
	void characterRows();
	void mapBoardCoordinates();

	std::unordered_map<std::wstring, std::pair<int, int>> boardCoordinates;
};