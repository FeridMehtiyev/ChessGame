#pragma once
#include <iostream>
#include <memory>
#include <vector>
#include "SceneObject.h" 
#include "ChessEngine.h"
#include "Constants.h"

class InputObject : public SceneObject {
public:
	InputObject();
	~InputObject() = default;

	void putOnInputTerminal(const std::wstring& message);
	void clearInputTerminal();
	void getFromInputTerminal();

	const std::wstring getInput() const;


	void prepareGraphicTyping();
	void typeGraphicCharacter(wchar_t c);
	void deleteGraphicCharacter();
	const std::wstring getGraphicInput() const;
	void clearGraphicInput();

private:
	std::wstring input;
	int cursorPositionY;

	std::wstring graphicInput; // Stores the word as the user types it in HD mode
	int typingCursorY;         // Remembers which line the user is typing on
};