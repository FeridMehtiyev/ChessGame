#include "MoveScreen.h"

MoveScreen::MoveScreen() : SceneObject(Constants::MOVE_SCREEN_OFFSET_X, Constants::MOVE_SCREEN_OFFSET_Y, Constants::MOVE_SCREEN_WIDTH, Constants::MOVE_SCREEN_HEIGHT) {
	for (int i = 0;i < this->objectWidth;i++) {
		objectBuffer[0][i] = L'█';
		objectBuffer[objectHeight - 1][i] = L'█';
	}
	for (int i = 0;i < this->objectHeight;i++) {
		objectBuffer[i][0] = L'█';
		objectBuffer[i][objectWidth - 1] = L'█';
	}
}

void MoveScreen::addMove(std::wstring move) {
    previousMoves.push_front(move);

    for (int y = 1; y < objectHeight - 1; y++)
        for (int x = 1; x < objectWidth - 1; x++)
            objectBuffer[y][x] = L' ';

    for (int y = 1; y < objectHeight - 1; y++) {
        int moveIndex = y - 1;
        if (moveIndex >= (int)previousMoves.size()) break;
        const std::wstring& m = previousMoves[moveIndex];
        for (int x = 1; x < objectWidth - 1 && (x - 1) < (int)m.length(); x++)
            objectBuffer[y][x] = m[x - 1];
    }
}