#include "InputObject.h"
#include "Terminal.h"


// 1. Call this right after you print "Please write your move:"
void InputObject::prepareGraphicTyping() {
	graphicInput = L"";
	typingCursorY = cursorPositionY; // Save the line we are typing on
}

// 2. Add a character and draw it to the buffer
void InputObject::typeGraphicCharacter(wchar_t c) {
	// Prevent typing outside the box
	if (graphicInput.length() < Constants::INPUT_OBJ_WIDTH - 4) {
		graphicInput += c;
		// Write the new character directly into the buffer memory
		objectBuffer[typingCursorY][graphicInput.length()] = c;
	}
}

// 3. Handle the Backspace key
void InputObject::deleteGraphicCharacter() {
	if (graphicInput.length() > 0) {
		// Erase the character from the buffer memory by overwriting it with a space
		objectBuffer[typingCursorY][graphicInput.length()] = L' ';
		graphicInput.pop_back();
	}
}

// 4. Get the final word when they press Enter
const std::wstring InputObject::getGraphicInput() const {
	return graphicInput;
}

// 5. Reset after they press Enter
void InputObject::clearGraphicInput() {
	graphicInput = L"";
}



InputObject::InputObject() : SceneObject(Constants::INPUT_OBJ_OFFSET_X, Constants::INPUT_OBJ_OFFSET_Y, Constants::INPUT_OBJ_WIDTH, Constants::INPUT_OBJ_HEIGHT){
	for (int i = 0;i < Constants::INPUT_OBJ_WIDTH;i++) {
		objectBuffer[0][i] = L'█';
		objectBuffer[Constants::INPUT_OBJ_HEIGHT - 1][i] = L'█';
	}
	for (int j = 0;j < Constants::INPUT_OBJ_HEIGHT;j++) {
		objectBuffer[j][0] = L'█';
		objectBuffer[j][Constants::INPUT_OBJ_WIDTH - 1] = L'█';
	}
	cursorPositionY = 1;
}

void InputObject::putOnInputTerminal(const std::wstring& message) {
	int i = 0, x=1;
	while (i < message.length()) {
		while (i < message.length() && x < Constants::INPUT_OBJ_WIDTH - 1) {
			objectBuffer[cursorPositionY][x] = message[i];
			i++;
			x++;
		}
		cursorPositionY++;
		x = 1;
	}
}

void InputObject::getFromInputTerminal(){
	Terminal::CursorToPosition(Constants::SCENE_OFFSET_X + Constants::INPUT_OBJ_OFFSET_X + 3, Constants::SCENE_OFFSET_Y + Constants::INPUT_OBJ_OFFSET_Y + cursorPositionY);
	input = L"";
	std::getline(std::wcin, input);
}

const std::wstring InputObject::getInput() const {
	return input;
}

void InputObject::clearInputTerminal() {
	for (int i = 1;i < Constants::INPUT_OBJ_HEIGHT-1;i++) {
		for (int j = 1;j < Constants::INPUT_OBJ_WIDTH - 1;j++) {
			objectBuffer[i][j] = L' ';
		}
	}
	cursorPositionY = 1;
}