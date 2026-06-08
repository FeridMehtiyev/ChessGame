#include "Game.h"

void ChessGame::initializeGame(int argc, char* argv[], bool useGraphics)
{
	this->isGraphicMode = useGraphics;

	if (!isGraphicMode) {
		Terminal::EnsureLegacyConsole(argc, argv);
		Terminal::TerminalInit();
	}
	else {
		graphicRenderer = std::make_shared<GraphicRenderer>();
		graphicRenderer->Initialize();
	}

	gameScene = std::make_unique<Scene>();
	gameScene->initializeScene();

	inputObj = std::make_shared<InputObject>();
	gameScene->addSceneObject(inputObj);

	blackNameBar = std::make_shared<PlayerNameBar>(Piece::color::Black);
	whiteNameBar = std::make_shared<PlayerNameBar>(Piece::color::White);

	evaluationBar = std::make_shared<EvaluationBar>();

	chessBoard = std::make_shared<BoardObject>();
	isEnemyBot = false;

	moveScreen = std::make_shared<MoveScreen>();

	Logger::log(L"Game is initialized in " + std::wstring(isGraphicMode ? L"Graphics" : L"Terminal") + L" mode.");
}

void ChessGame::gameSelection() {
	bool val = true;
	std::wstring message1 = L"Please select the game mode you want to play!";
	std::wstring message2 = L" Standart[1]  |  Against a bot [2] ";
	while (val) {
		inputObj->clearInputTerminal();
		inputObj->putOnInputTerminal(message1);
		inputObj->putOnInputTerminal(message2);
		renderScene();
		std::wstring input = getPlayerInput();
		if ((message1== L"Please select the game mode you want to play!" && input!=L"1" && input!=L"2") || (input!=L"1" && input!=L"2" && input!=L"3" && input!=L"4")) {
			
			Logger::logError(L"Wrong input selected in selection screen" + input);
			inputObj->clearInputTerminal();
			inputObj->putOnInputTerminal(L"Please use only correct options (1 or 2)!");
			renderScene();
			Sleep(1500);
		}
		else {
			if (input == L"1" && message1 == L"Please select the game mode you want to play!")
			{
				isEnemyBot = false;
				chessApi = std::make_unique<ChessApi>(Difficulty::Impossible, Piece::color::Black);
				val = false;
				break;
			}
			else if(message1 == L"Please select the game mode you want to play!")
			{
				isEnemyBot = true;
				message1 = L"Please select the difficulty: ";
				message2 = L" Easy[1] | Normal [2] | Hard[3] | Impossible[4]";
			}
			else if(input == L"1"){
				chessApi = std::make_unique<ChessApi>(Difficulty::Easy, Piece::color::Black);
				val = false;
				break;
			}
			else if (input == L"2") {
				chessApi = std::make_unique<ChessApi>(Difficulty::Normal, Piece::color::Black);
				val = false;
				break;
			}
			else if (input == L"3") {
				chessApi = std::make_unique<ChessApi>(Difficulty::Hard, Piece::color::Black);
				val = false;
				break;
			}
			else {
				chessApi = std::make_unique<ChessApi>(Difficulty::Impossible, Piece::color::Black);
				val = false;
				break;
			}
		}
	}


	while (true) {
		inputObj->clearInputTerminal();
		inputObj->putOnInputTerminal(L"Please select the game mode you want to play!");
		inputObj->putOnInputTerminal(L" Standart[1]  |  Chess960[2] ");
		renderScene();
		std::wstring input = getPlayerInput();
		if (input != L"1" && input != L"2") {
			inputObj->clearInputTerminal();
			inputObj->putOnInputTerminal(L"Please use only correct options (1 or 2)!");
			renderScene();
			Sleep(1500);
		}
		else {
			if (input == L"1") {
				chessEngine = std::make_shared<ChessEngine>(GameType::Standard);
			}
			else {
				chessEngine = std::make_shared<ChessEngine>(GameType::Chess960);
			}
			chessEngine->initializeEngine();
			chessBoard->updateObject(chessEngine->getBoardState());

			gameScene->addSceneObject(chessBoard);
			gameScene->addSceneObject(blackNameBar);
			gameScene->addSceneObject(whiteNameBar);
			gameScene->addSceneObject(evaluationBar);
			gameScene->addSceneObject(moveScreen);

			renderScene();
			return;
		}
	}
	Logger::log(L"Game mode selected");
}

void ChessGame::RunGame()
{
	while(!chessEngine->isGameOver)
	{
		inputObj->clearInputTerminal();
		renderScene();

		std::wstring playerColor = (chessEngine->whosTurn ? L"White" : L"Black");
		if(!isEnemyBot || playerColor==L"White") inputObj->putOnInputTerminal(playerColor + L"'s turn to play, please write your move ( ex: E2E4 ): ");
		chessApi->sendRequest(chessEngine->getBoardState(), chessEngine->lastMove, chessEngine->whosTurn);
		evaluationBar->updateEvaluation(chessApi->getCurrentPercentage());
				
		renderScene();
		std::wstring input;
		if (isEnemyBot && playerColor == L"Black") {
			input = chessApi->getBotMove();
		}
		else {
			input = getPlayerInput();
		}

		if (input == L"") {
			inputObj->putOnInputTerminal(L"Error: Bot or Input failed. Waiting 3 seconds...");
			renderScene();

			Sleep(3000);
			continue;
		}
		int res = chessEngine->movePiece(input);
		if (res== 0) {
			inputObj->putOnInputTerminal(L"Illegal move!");
			renderScene();
			Sleep(1500);
		}
		else if (res == 2) {
			if(!isEnemyBot || playerColor==L"White") inputObj->putOnInputTerminal(L"Which piece you want to promote to? (Q, N-knight, B, R): ");
			renderScene();
			std::wstring decision;
			if (isEnemyBot && playerColor != L"White" && chessApi->getIsPromoted()) decision = chessApi->getPromotedPiece();
			else {
				decision = getPlayerInput();
			}
			if (decision == L"Q") {
				chessEngine->promotePawn(std::wstring{ input[2], input[3] }, ChessEngine::QUEEN);
			}
			else if (decision == L"N") {
				chessEngine->promotePawn(std::wstring{ input[2], input[3] }, ChessEngine::KNIGHT);
			}
			else if (decision == L"B") {
				chessEngine->promotePawn(std::wstring{ input[2], input[3] }, ChessEngine::BISHOP);
			}	
			else if (decision == L"R") {
				chessEngine->promotePawn(std::wstring{ input[2], input[3] }, ChessEngine::ROOK);
			}
		}
		if(res!=0) moveScreen->addMove(input);
		chessBoard->updateObject(chessEngine->getBoardState());
		blackNameBar->updateCapturedEnemyPieces(chessEngine->getBoardState(), chessEngine->getPieces());
		whiteNameBar->updateCapturedEnemyPieces(chessEngine->getBoardState(), chessEngine->getPieces());
		int result = chessEngine->checkGameStatus((playerColor == L"White" ? Piece::color::Black : Piece::color::White));
		if (result == -1) {
			inputObj->clearInputTerminal();
			inputObj->putOnInputTerminal(playerColor + L" have won the game!");
			renderScene();
			Sleep(10000);
			return;
		}
		else if (result == 2) {
			inputObj->clearInputTerminal();
			inputObj->putOnInputTerminal(L" It is a tie!!");
			renderScene();
			Sleep(10000);
			return;
		}
	}
}

void ChessGame::renderScene() {
	gameScene->updateScene();
	if (isGraphicMode && graphicRenderer) {
		graphicRenderer->DrawFrame(gameScene->getBuffer());
	}
	else {
		gameScene->printScene();
	}
}

std::wstring ChessGame::getPlayerInput() {
	if (isGraphicMode) {
		inputObj->prepareGraphicTyping();
		bool submitted = false;

		// Non-blocking 60FPS loop! Spins until they press ENTER.
		while (!submitted && !graphicRenderer->IsWindowClosed()) {
			submitted = graphicRenderer->PollInput(inputObj);

			// Instantly draw the newly typed letter to the screen
			renderScene();
		}

		std::wstring finalInput = inputObj->getGraphicInput();
		inputObj->clearGraphicInput();
		return finalInput;
	}
	else {
		// Standard blocking terminal input
		inputObj->getFromInputTerminal();
		return inputObj->getInput();
	}
}

void ChessGame::DestroyGame()
{
	gameScene->destroyScene();
}