#pragma once
#include <string>

namespace Constants
{
	const int BOARD_WIDTH = 36;
	const int BOARD_HEIGHT = 18;

	const int TERMINAL_WIDTH = 90;
	const int TERMINAL_HEIGHT = 46;

	const int SCENE_WIDTH=80;
	const int SCENE_HEIGHT=40;

	const int SCENE_OFFSET_X = 5;
	const int SCENE_OFFSET_Y = 2;

	const int BOARD_OFFSET_X = 2;
	const int BOARD_OFFSET_Y = 3;

	const int PLAYER_B_OFFSET_X = 2;
	const int PLAYER_B_OFFSET_Y = 0;
	const int PLAYER_B_WIDTH = 36;
	const int PLAYER_B_HEIGHT = 2;

	const int PLAYER_W_OFFSET_X = 2;
	const int PLAYER_W_OFFSET_Y = 22;
	const int PLAYER_W_WIDTH = 36;
	const int PLAYER_W_HEIGHT = 2;

	const int EVALUATION_BAR_OFFSET_X = 40;
	const int EVALUATION_BAR_OFFSET_Y = 0;
	const int EVALUATION_BAR_WIDTH = 1;
	const int EVALUATION_BAR_HEIGHT = 23;

	const int MOVE_SCREEN_OFFSET_X = 42;
	const int MOVE_SCREEN_OFFSET_Y = 0;
	const int MOVE_SCREEN_WIDTH = 36;
	const int MOVE_SCREEN_HEIGHT = 20;

	const int INPUT_OBJ_OFFSET_X = 0;
	const int INPUT_OBJ_OFFSET_Y = 25;
	const int INPUT_OBJ_WIDTH = 65;
	const int INPUT_OBJ_HEIGHT = 15;


	namespace ChessPieces
	{
		const std::wstring BLACK_KING = L"\u2654";
		const std::wstring BLACK_QUEEN = L"\u2655";
		const std::wstring BLACK_BISHOP = L"\u2657";
		const std::wstring BLACK_KNIGHT = L"\u2658";
		const std::wstring BLACK_ROOK = L"\u2656";
		const std::wstring BLACK_PAWN = L"\u2659";

		const std::wstring WHITE_KING = L"\u265A";
		const std::wstring WHITE_QUEEN = L"\u265B";
		const std::wstring WHITE_BISHOP = L"\u265D";
		const std::wstring WHITE_KNIGHT = L"\u265E";
		const std::wstring WHITE_ROOK = L"\u265C";
		const std::wstring WHITE_PAWN = L"\u265F";
	}

	namespace Characters
	{
		const std::wstring EMPTY_SQUARE = L" ";
		const std::wstring HORIZONTAL_BORDER = L"─";
		const std::wstring VERTICAL_BORDER = L"│";
		const std::wstring TOP_LEFT_CORNER = L"┌";
		const std::wstring TOP_RIGHT_CORNER = L"┐";
		const std::wstring BOTTOM_LEFT_CORNER = L"└";
		const std::wstring BOTTOM_RIGHT_CORNER = L"┘";
		const std::wstring LEFT_T_BORDER = L"├";
		const std::wstring RIGHT_T_BORDER = L"┤";
		const std::wstring TOP_T_BORDER = L"┬";
		const std::wstring BOTTOM_T_BORDER = L"┴";
		const std::wstring CROSS_BORDER = L"┼";
	}
}