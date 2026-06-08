#pragma once

#include "SceneObject.h"
#include <deque>

class MoveScreen : public SceneObject
{
public:
	~MoveScreen() = default;
	MoveScreen();

	void addMove(std::wstring move);
private:

	
	std::deque<std::wstring> previousMoves;
};