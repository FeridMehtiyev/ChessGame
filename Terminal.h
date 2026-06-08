#pragma once
#include <Windows.h>
#include <cstdlib>
#include "Constants.h"
#include <fcntl.h>
#include <io.h>
#include "Logger.h"

#define WIN32_LEAN_AND_MEAN


class Terminal
{
public:
	static void TerminalInit();

	static void CursorToPosition(int x, int y);

	static void EnsureLegacyConsole(int argc, char* argv[]);

private:
	static void ChangeTerminalSize(int width, int height);

	static void HideCursor();
};