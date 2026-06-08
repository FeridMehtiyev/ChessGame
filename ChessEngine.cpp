#include "ChessEngine.h"
#include <algorithm>

ChessEngine::ChessEngine(const GameType& type) {
	gameType = type;
	isGameOver = false;
	lastMove = L"";
	moveCount = 0;
}

std::vector<std::shared_ptr<Piece>> ChessEngine::getPieces() const {
	return pieces;
}

int ChessEngine::movePiece(const std::wstring& move) {
	if (!checkTurn(move) || !isMoveValid(move)) return 0;

	bool destinationWasEmpty = !boardState.contains(std::wstring{ move[2], move[3] });

	std::weak_ptr<Piece> selected = boardState[std::wstring{ move[0], move[1] }];
	boardState[std::wstring{ move[2], move[3] }] = selected;
	boardState.erase(std::wstring{ move[0], move[1] });

	boardState[std::wstring{ move[2], move[3] }].lock()->hasMoved = true;
	boardState[std::wstring{ move[2], move[3] }].lock()->setCurrentPosition(std::wstring{ move[2],move[3] });

	lastMovedPiece = boardState[std::wstring{ move[2], move[3] }].lock();

	if (lastMovedPiece.lock()->isPawn() && move[0] != move[2] && destinationWasEmpty) {
		boardState.erase(std::wstring{ move[2], move[1] });
	}

	if (lastMovedPiece.lock()->isKing()) {
		int fileDiff = move[2] - move[0];
		if (fileDiff == 2) {
			wchar_t rank = move[3];
			std::wstring rookFrom{ L'H', rank };
			std::wstring rookTo{ L'F', rank };
			boardState[rookTo] = boardState[rookFrom];
			boardState[rookTo].lock()->hasMoved = true;
			boardState[rookTo].lock()->setCurrentPosition(rookTo);
			boardState.erase(rookFrom);
		}
		else if (fileDiff == -2) {
			wchar_t rank = move[3];
			std::wstring rookFrom{ L'A', rank };
			std::wstring rookTo{ L'D', rank };
			boardState[rookTo] = boardState[rookFrom];
			boardState[rookTo].lock()->hasMoved = true;
			boardState[rookTo].lock()->setCurrentPosition(rookTo);
			boardState.erase(rookFrom);
		}
	}

	if (lastMovedPiece.lock()->isPawn()) {
		bool promoted = (lastMovedPiece.lock()->pieceColor == Piece::color::White && move[3] == L'8')
			|| (lastMovedPiece.lock()->pieceColor == Piece::color::Black && move[3] == L'1');
		if (promoted) {
			lastMove = move;
			moveCount++;
			whosTurn = !whosTurn;
			return 2;
		}
	}

	lastMove = move;
	moveCount++;
	whosTurn = !whosTurn;

	return 1;
}

int ChessEngine::checkGameStatus(Piece::color whichColor) {
	std::vector<std::pair<std::wstring, std::weak_ptr<Piece>>> safePieceList;
	for (const auto& pair : boardState) {
		if (pair.second.lock()->pieceColor == whichColor) {
			safePieceList.push_back(pair);
		}
	}

	for (const auto& pair : safePieceList) {
		std::wstring currentPos = pair.first;
		auto moves = pair.second.lock()->possibleMoves();

		for (std::wstring& dest : moves) {
			std::wstring fullMove = currentPos + dest;
			if (isMoveValid(fullMove)) {
				return 0;
			}
		}
	}

	if (isChecked(whichColor)) {
		return -1;
	}
	else {
		return 2;
	}
}

void ChessEngine::promotePawn(const std::wstring& position, const ChessPiece desiredPiece) {

	std::shared_ptr<Piece> newVersion;

	switch (desiredPiece) {
	case KING:
		return;
	case PAWN:
		return;
	case KNIGHT:
		newVersion = std::make_shared<Knight>(lastMovedPiece.lock()->pieceColor, position);
		break;
	case BISHOP:
		newVersion = std::make_shared<Bishop>(lastMovedPiece.lock()->pieceColor, position);
		break;
	case ROOK:
		newVersion = std::make_shared<Rook>(lastMovedPiece.lock()->pieceColor, position);
		break;
	case QUEEN:
		newVersion = std::make_shared<Queen>(lastMovedPiece.lock()->pieceColor, position);
		break;
	}
	pieces.push_back(newVersion);
	boardState[position] = newVersion;
	pieces.erase(std::remove(pieces.begin(), pieces.end(), lastMovedPiece.lock()), pieces.end());
}

std::unordered_map<std::wstring, std::weak_ptr<Piece>> ChessEngine::getBoardState() const {
	return boardState;
}

void ChessEngine::initializeEngine()
{
	placePieces();

	for (size_t i = 0; i < pieces.size();i++) {
		boardState[pieces[i]->getCurrentPosition()] = pieces[i];
	}
}

void ChessEngine::placePieces() {
	if (gameType == GameType::Standard) {
		whosTurn = true;//white

		//pawns
		for (wchar_t file = L'A'; file <= L'H'; file++) {
			pieces.push_back(std::make_shared<Pawn>(Piece::color::White, std::wstring{ file, L'2' }));
			pieces.push_back(std::make_shared<Pawn>(Piece::color::Black, std::wstring{ file, L'7' }));
		}
		//rooks
		pieces.push_back(std::make_shared<Rook>(Piece::color::White, L"A1"));
		pieces.push_back(std::make_shared<Rook>(Piece::color::White, L"H1"));
		pieces.push_back(std::make_shared<Rook>(Piece::color::Black, L"A8"));
		pieces.push_back(std::make_shared<Rook>(Piece::color::Black, L"H8"));
		//knights
		pieces.push_back(std::make_shared<Knight>(Piece::color::White, L"B1"));
		pieces.push_back(std::make_shared<Knight>(Piece::color::White, L"G1"));
		pieces.push_back(std::make_shared<Knight>(Piece::color::Black, L"B8"));
		pieces.push_back(std::make_shared<Knight>(Piece::color::Black, L"G8"));
		//bishops
		pieces.push_back(std::make_shared<Bishop>(Piece::color::White, L"C1"));
		pieces.push_back(std::make_shared<Bishop>(Piece::color::White, L"F1"));
		pieces.push_back(std::make_shared<Bishop>(Piece::color::Black, L"C8"));
		pieces.push_back(std::make_shared<Bishop>(Piece::color::Black, L"F8"));
		//queens
		pieces.push_back(std::make_shared<Queen>(Piece::color::White, L"D1"));
		pieces.push_back(std::make_shared<Queen>(Piece::color::Black, L"D8"));
		//kings
		pieces.push_back(std::make_shared<King>(Piece::color::White, L"E1"));
		pieces.push_back(std::make_shared<King>(Piece::color::Black, L"E8"));
	}
	else if (gameType == GameType::Chess960) {
		whosTurn = true; //white

		for (wchar_t file = L'A'; file <= L'H'; file++) {
			pieces.push_back(std::make_shared<Pawn>(Piece::color::White, std::wstring{ file, L'2' }));
			pieces.push_back(std::make_shared<Pawn>(Piece::color::Black, std::wstring{ file, L'7' }));
		}

		auto seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
		std::mt19937 gen(static_cast<unsigned int>(seed));
		std::vector<wchar_t> backRank(8, L' ');

		auto placeInEmpty = [&](int emptySlot, wchar_t piece) {
			int count = 0;
			for (int i = 0; i < 8; ++i) {
				if (backRank[i] == L' ') {
					if (count == emptySlot) {
						backRank[i] = piece;
						return;
					}
					count++;
				}
			}
			};

		std::uniform_int_distribution<> dis4(0, 3);
		backRank[dis4(gen) * 2] = L'B';
		backRank[dis4(gen) * 2 + 1] = L'B'; 

		std::uniform_int_distribution<> dis6(0, 5);
		placeInEmpty(dis6(gen), L'Q');

		std::uniform_int_distribution<> dis5(0, 4);
		placeInEmpty(dis5(gen), L'N');
		std::uniform_int_distribution<> dis4_k(0, 3);
		placeInEmpty(dis4_k(gen), L'N');

		placeInEmpty(0, L'R');
		placeInEmpty(0, L'K');
		placeInEmpty(0, L'R');

		for (int i = 0; i < 8; ++i) {
			wchar_t file = L'A' + i;
			std::wstring whitePos = { file, L'1' };
			std::wstring blackPos = { file, L'8' };

			if (backRank[i] == L'R') {
				pieces.push_back(std::make_shared<Rook>(Piece::color::White, whitePos));
				pieces.push_back(std::make_shared<Rook>(Piece::color::Black, blackPos));
			}
			else if (backRank[i] == L'N') {
				pieces.push_back(std::make_shared<Knight>(Piece::color::White, whitePos));
				pieces.push_back(std::make_shared<Knight>(Piece::color::Black, blackPos));
			}
			else if (backRank[i] == L'B') {
				pieces.push_back(std::make_shared<Bishop>(Piece::color::White, whitePos));
				pieces.push_back(std::make_shared<Bishop>(Piece::color::Black, blackPos));
			}
			else if (backRank[i] == L'Q') {
				pieces.push_back(std::make_shared<Queen>(Piece::color::White, whitePos));
				pieces.push_back(std::make_shared<Queen>(Piece::color::Black, blackPos));
			}
			else if (backRank[i] == L'K') {
				pieces.push_back(std::make_shared<King>(Piece::color::White, whitePos));
				pieces.push_back(std::make_shared<King>(Piece::color::Black, blackPos));
			}
		}
	}
}

bool ChessEngine::isMoveValid(const std::wstring& move)
{
	if (!validateMoveFormat(move)) return false;

	std::shared_ptr<Piece> selected;
	if (boardState.contains(std::wstring{ move[0],move[1] })) {
		selected = boardState[std::wstring{ move[0], move[1] }].lock();
	}

	if (!selected) return false;

	if (!validateMoveLogic(move)) {
		if (selected->isKing()) {
			bool shortCastle = validateMoveLogicShortCastle(move);
			bool longCastle = validateMoveLogicLongCastle(move);
			if (shortCastle || longCastle) {
				if (isChecked(selected->pieceColor)) return false; // can't castle while in check

				// king can't pass through an attacked square while castling
				// short castle king passes through F-file, long castle through D-file

				wchar_t rank = move[1];
				wchar_t intermediateFile = shortCastle ? L'F' : L'D';
				std::wstring intermediateMove = std::wstring{ move[0], rank, intermediateFile, rank };
				if (simulateIfWillBeChecked(intermediateMove)) return false;

				return !simulateIfWillBeChecked(move);
			}
		}
		return false;
	}

	return !simulateIfWillBeChecked(move);
}

bool ChessEngine::checkTurn(const std::wstring& move) {
	if (!boardState.contains(std::wstring{ move[0], move[1] })) return false;

	Piece::color wantedColor = (whosTurn ? Piece::color::White : Piece::color::Black);
	// E2E4

	return boardState[std::wstring{ move[0], move[1] }].lock()->pieceColor == wantedColor;
}

bool ChessEngine::simulateIfWillBeChecked(const std::wstring& move) {
	std::wstring current = std::wstring{ move[0], move[1] };
	std::wstring destination = std::wstring{ move[2], move[3] };

	std::weak_ptr<Piece> selected;
	if (!boardState.contains(current)) return false;
	selected = boardState[current];

	std::weak_ptr<Piece> destElement;
	if (boardState.contains(destination)) destElement = boardState[destination];

	// if this is an en passant move, also temporarily remove the captured pawn during simulation
	std::wstring enPassantSquare;
	std::weak_ptr<Piece> enPassantPawn;
	bool isEnPassant = false;
	if (selected.lock()->isPawn() && move[0] != move[2] && !boardState.contains(destination)) {
		enPassantSquare = std::wstring{ move[2], move[1] };
		if (boardState.contains(enPassantSquare)) {
			enPassantPawn = boardState[enPassantSquare];
			isEnPassant = true;
		}
	}

	boardState.erase(current);
	boardState[destination] = selected;
	if (isEnPassant) boardState.erase(enPassantSquare);

	bool result = isChecked(selected.lock()->pieceColor);

	boardState[current] = selected;
	if (destElement.lock()) boardState[destination] = destElement;
	else boardState.erase(destination);
	if (isEnPassant) boardState[enPassantSquare] = enPassantPawn;

	return result;
}

bool ChessEngine::validateMoveFormat(const std::wstring& move)
{
	if (move.length() != 4) return false;
	wchar_t fromFile = move[0];
	wchar_t fromRank = move[1];
	wchar_t toFile = move[2];
	wchar_t toRank = move[3];
	if (fromFile < L'A' || fromFile > L'H') return false;
	if (fromRank < L'1' || fromRank > L'8') return false;
	if (toFile < L'A' || toFile > L'H') return false;
	if (toRank < L'1' || toRank > L'8') return false;
	return true;
}

bool ChessEngine::validateMoveLogic(const std::wstring& move) {
	std::weak_ptr<Piece> selectedElement;

	if (boardState.contains(std::wstring{ move[0],move[1] })) {
		selectedElement = boardState[std::wstring{ move[0],move[1] }];
	}

	if (boardState.contains(std::wstring{ move[2], move[3] })) {
		std::weak_ptr<Piece> temp = boardState[std::wstring{ move[2], move[3] }].lock();
		if (temp.lock()->pieceColor == selectedElement.lock()->pieceColor) return false;
	}

	std::vector<std::wstring> possibleMoves = selectedElement.lock()->possibleMoves();
	if (std::find(possibleMoves.begin(), possibleMoves.end(), std::wstring{ move[2],move[3] }) == possibleMoves.end()) {
		return false;
	}

	if (selectedElement.lock()->isBishop() && !validateMoveLogicBishop(move)) return false;
	if (selectedElement.lock()->isRook() && !validateMoveLogicRook(move)) return false;
	if (selectedElement.lock()->isQueen() && !validateMoveLogicQueen(move)) return false;
	if (selectedElement.lock()->isPawn() && !validateMoveLogicPawn(move)) return false;

	return true;
}

bool ChessEngine::validateMoveLogicPawn(const std::wstring& move) {
	wchar_t currentCol = move[1];
	wchar_t currentRow = move[0];
	auto piece = boardState[std::wstring{ move[0], move[1] }].lock();
	bool isWhite = (piece->pieceColor == Piece::color::White);
	int dir = isWhite ? 1 : -1;

	if (move[2] == currentRow) { // straight move
		if (move[3] == currentCol + dir)
			return !boardState.contains(std::wstring{ move[2], move[3] });
		if (move[3] == currentCol + 2 * dir)
			return !boardState.contains(std::wstring{ move[2], move[3] })
			&& !boardState.contains(std::wstring{ move[2], static_cast<wchar_t>(move[3] - dir) });
	}
	else { // diagonal move
		if (boardState.contains(std::wstring{ move[2], move[3] })) return true; // normal capture

		// en passant — only valid if the adjacent enemy pawn literally just double-jumped last turn
		std::wstring adjacentSquare{ move[2], currentCol };
		if (boardState.contains(adjacentSquare)) {
			auto adjacent = boardState[adjacentSquare].lock();
			bool justDoubleJumped = !lastMove.empty()
				&& lastMove[2] == move[2]
				&& lastMove[3] == currentCol
				&& (lastMove[3] - lastMove[1] == 2 || lastMove[1] - lastMove[3] == 2)
				&& adjacent->isPawn()
				&& adjacent->pieceColor != piece->pieceColor;
			if (justDoubleJumped) return true;
		}
		return false;
	}
	return false;
}

bool ChessEngine::validateMoveLogicRook(const std::wstring& move) {
	std::wstring currentPosition = std::wstring{ move[0], move[1] };
	std::wstring destionation = std::wstring{ move[2], move[3] };
	int columnDifference = destionation[1] - currentPosition[1];
	int rowDifference = destionation[0] - currentPosition[0];
	if (columnDifference != 0) {
		if (columnDifference > 0) {
			for (int i = currentPosition[1] + 1;i < destionation[1];i++) {
				if (boardState.contains(std::wstring{ currentPosition[0],static_cast<wchar_t>(i) })) return false;
			}
		}
		else {
			for (int i = currentPosition[1] - 1;i > destionation[1];i--) {
				if (boardState.contains(std::wstring{ currentPosition[0],static_cast<wchar_t>(i) })) return false;
			}
		}
	}
	else {
		if (rowDifference > 0) {
			for (int i = currentPosition[0] + 1;i < destionation[0];i++) {
				if (boardState.contains(std::wstring{ static_cast<wchar_t>(i),currentPosition[1] })) return false;
			}
		}
		else {
			for (int i = currentPosition[0] - 1;i > destionation[0];i--) {
				if (boardState.contains(std::wstring{ static_cast<wchar_t>(i),currentPosition[1] })) return false;
			}
		}
	}
	return true;
}

bool ChessEngine::validateMoveLogicBishop(const std::wstring& move) {
	std::wstring currentPosition = std::wstring{ move[0], move[1] };
	std::wstring destionation = std::wstring{ move[2], move[3] };
	int columnDifference = destionation[1] - currentPosition[1];
	int rowDifference = destionation[0] - currentPosition[0];

	if (columnDifference > 0) {
		if (rowDifference > 0) {
			for (int column = currentPosition[1] + 1, row = currentPosition[0] + 1;column < destionation[1] && row < destionation[0];column++, row++) {
				if (boardState.contains(std::wstring{ static_cast<wchar_t>(row), static_cast<wchar_t>(column) })) return false;
			}
		}
		else {
			for (int column = currentPosition[1] + 1, row = currentPosition[0] - 1;column < destionation[1] && row > destionation[0];column++, row--) {
				if (boardState.contains(std::wstring{ static_cast<wchar_t>(row), static_cast<wchar_t>(column) })) return false;
			}
		}
	}
	else {
		if (rowDifference > 0) {
			for (int column = currentPosition[1] - 1, row = currentPosition[0] + 1;column > destionation[1] && row < destionation[0];column--, row++) {
				if (boardState.contains(std::wstring{ static_cast<wchar_t>(row), static_cast<wchar_t>(column) })) return false;
			}
		}
		else {
			for (int column = currentPosition[1] - 1, row = currentPosition[0] - 1;column > destionation[1] && row > destionation[0];column--, row--) {
				if (boardState.contains(std::wstring{ static_cast<wchar_t>(row), static_cast<wchar_t>(column) })) return false;
			}
		}
	}
	return true;
}

bool ChessEngine::validateMoveLogicQueen(const std::wstring& move) {
	std::wstring currentPosition = std::wstring{ move[0], move[1] };
	std::wstring destionation = std::wstring{ move[2], move[3] };
	int columnDifference = destionation[1] - currentPosition[1];
	int rowDifference = destionation[0] - currentPosition[0];
	if (columnDifference != 0 && rowDifference != 0) return validateMoveLogicBishop(move);
	else return validateMoveLogicRook(move);
}

bool ChessEngine::validateMoveLogicShortCastle(const std::wstring& move) {
	std::shared_ptr<Piece> selectedElement;

	if (boardState.contains(std::wstring{ move[0],move[1] })) {
		selectedElement = boardState[std::wstring{ move[0],move[1] }].lock();
	}

	wchar_t expectedFile = (selectedElement->pieceColor == Piece::color::White) ? L'G' : L'G';
	wchar_t expectedRank = (selectedElement->pieceColor == Piece::color::White) ? L'1' : L'8';
	if (move[2] != expectedFile || move[3] != expectedRank) return false;

	if (selectedElement->isKing() && selectedElement->pieceColor == Piece::color::White) {
		if (selectedElement->hasMoved) return false;
		if (!boardState.contains(L"H1")) return false;
		std::shared_ptr<Piece> wrook = boardState[L"H1"].lock();
		if (!wrook->isRook() || wrook->hasMoved || wrook->pieceColor != Piece::color::White) return false;
		if (boardState.contains(L"F1") || boardState.contains(L"G1")) return false;
	}
	else if (selectedElement->isKing() && selectedElement->pieceColor == Piece::color::Black) {
		if (selectedElement->hasMoved) return false;
		if (!boardState.contains(L"H8")) return false;
		std::shared_ptr<Piece> wrook = boardState[L"H8"].lock();
		if (!wrook->isRook() || wrook->hasMoved || wrook->pieceColor != Piece::color::Black) return false;
		if (boardState.contains(L"F8") || boardState.contains(L"G8")) return false;
	}
	else return false;

	return true;
}

bool ChessEngine::validateMoveLogicLongCastle(const std::wstring& move) {
	std::shared_ptr<Piece> selectedElement;

	if (boardState.contains(std::wstring{ move[0],move[1] })) {
		selectedElement = boardState[std::wstring{ move[0],move[1] }].lock();
	}

	wchar_t expectedFile = (selectedElement->pieceColor == Piece::color::White) ? L'C' : L'C';
	wchar_t expectedRank = (selectedElement->pieceColor == Piece::color::White) ? L'1' : L'8';
	if (move[2] != expectedFile || move[3] != expectedRank) return false;

	if (selectedElement->isKing() && selectedElement->pieceColor == Piece::color::White) {
		if (selectedElement->hasMoved) return false; 
		if (!boardState.contains(L"A1")) return false;
		std::shared_ptr<Piece> wrook = boardState[L"A1"].lock();
		if (!wrook->isRook() || wrook->hasMoved || wrook->pieceColor != Piece::color::White) return false;
		if (boardState.contains(L"B1") || boardState.contains(L"C1") || boardState.contains(L"D1")) return false;
	}
	else if (selectedElement->isKing() && selectedElement->pieceColor == Piece::color::Black) {
		if (selectedElement->hasMoved) return false; 
		if (!boardState.contains(L"A8")) return false;
		std::shared_ptr<Piece> wrook = boardState[L"A8"].lock();
		if (!wrook->isRook() || wrook->hasMoved || wrook->pieceColor != Piece::color::Black) return false;
		if (boardState.contains(L"B8") || boardState.contains(L"C8") || boardState.contains(L"D8")) return false;
	}
	else return false;

	return true;
}

bool ChessEngine::isChecked(Piece::color whichColor) {
	Piece::color currentColor = whichColor;
	Piece::color enemyColor = (currentColor == Piece::color::White ? Piece::color::Black : Piece::color::White);

	std::wstring kingPos;
	for (auto& [pos, weakPiece] : boardState) {
		auto p = weakPiece.lock();
		if (p && p->isKing() && p->pieceColor == currentColor) {
			kingPos = pos;
			break;
		}
	}
	if (kingPos.empty()) return false;

	std::vector<std::weak_ptr<Piece>> enemyPieces;
	for (const auto& pair : boardState) {
		if (pair.second.lock()->pieceColor == enemyColor) enemyPieces.push_back(pair.second.lock());
	}

	for (size_t i = 0;i < enemyPieces.size();i++) {
		std::wstring enemyPosition = enemyPieces[i].lock()->getCurrentPosition();
		if (validateMoveFormat(enemyPosition + kingPos) && validateMoveLogic(enemyPosition + kingPos)) return true;
	}
	return false;
}


/*
k
 b
    
    
	 k


*/