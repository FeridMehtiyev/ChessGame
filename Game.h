#pragma once
#include "Constants.h"
#include "ChessEngine.h"
#include "Piece.h"
#include <memory>
#include <string>
#include <unordered_map>

#ifdef _WIN32
#include "Scene.h"
#include "Terminal.h"
#include "Logger.h"
#include "BoardObject.h"
#include "InputObject.h"
#include "PlayerNameBar.h"
#include "ChessApi.h"
#include "EvaluationBar.h"
#include "MoveScreen.h"
#include "GraphicRenderer.h"
#endif

class ChessGame
{
public:
    void initializeGame(int argc, char* argv[], bool useGraphics);
    void gameSelection();
    void RunGame();
    void DestroyGame();
    std::wstring getBoardInCanonical(
        std::unordered_map<std::wstring, std::weak_ptr<Piece>> boardState);
    std::weak_ptr<ChessEngine> getEngine() const { return chessEngine; }
    void RunTestMode();
    void forceTestMode();
    std::wstring getGameResultString() const;

private:
    void updateGame();
    void renderScene();
    std::wstring getPlayerInput();

#ifdef _WIN32
    std::unique_ptr<Scene>           gameScene;
    std::shared_ptr<BoardObject>     chessBoard;
    std::shared_ptr<InputObject>     inputObj;
    std::shared_ptr<PlayerNameBar>   blackNameBar, whiteNameBar;
    std::unique_ptr<ChessApi>        chessApi;
    std::shared_ptr<EvaluationBar>   evaluationBar;
    std::shared_ptr<MoveScreen>      moveScreen;
    std::shared_ptr<GraphicRenderer> graphicRenderer;
#endif

    std::shared_ptr<ChessEngine>     chessEngine;
    bool isGraphicMode = false;
    bool isEnemyBot = false;
    bool isTestMode = false;
    std::wstring gameResult = L"?-?";
};