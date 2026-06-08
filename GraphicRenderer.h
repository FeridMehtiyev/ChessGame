#pragma once
#include <vector>
#include <string>
#include <memory>
#include <unordered_map>
#include "Constants.h"
#include "InputObject.h"

class GraphicRenderer {
public:
    GraphicRenderer();
    ~GraphicRenderer();
    void Initialize();
    void DrawFrame(const std::vector<std::wstring>& sceneBuffer);
    bool PollInput(std::shared_ptr<InputObject> inputObj);
    void Close();
    bool IsWindowClosed();
private:
    void LoadAssets();
    void UnloadAssets();
};