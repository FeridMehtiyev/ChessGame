#include "GraphicRenderer.h"
#include "raylib.h"
#include "InputObject.h"
#include <cwctype>

const int CELL_W = 15;
const int CELL_H = 30;

static Texture2D texBoard;
static std::unordered_map<wchar_t, Texture2D> texPieces;
static Font hdFont;

// --- NEW VIRTUAL RESOLUTION VARIABLES ---
static RenderTexture2D renderTarget;
// CHANGE THIS NUMBER TO SCALE THE ENTIRE WINDOW UP OR DOWN
const float WINDOW_SCALE = 1.5f;
// ----------------------------------------

GraphicRenderer::GraphicRenderer() {}
GraphicRenderer::~GraphicRenderer() {}

void GraphicRenderer::LoadAssets() {
    texBoard = LoadTexture("assets/board.png");

    // CRITICAL: Ensure the file is in /assets/ and named font.ttf
    hdFont = LoadFontEx("assets/font.ttf", 40, 0, 250);
    if (hdFont.texture.id == 0) hdFont = GetFontDefault();

    // Map your pieces
    texPieces[Constants::ChessPieces::WHITE_PAWN[0]] = LoadTexture("assets/w_pawn.png");
    texPieces[Constants::ChessPieces::WHITE_KNIGHT[0]] = LoadTexture("assets/w_knight.png");
    texPieces[Constants::ChessPieces::WHITE_BISHOP[0]] = LoadTexture("assets/w_bishop.png");
    texPieces[Constants::ChessPieces::WHITE_ROOK[0]] = LoadTexture("assets/w_rook.png");
    texPieces[Constants::ChessPieces::WHITE_QUEEN[0]] = LoadTexture("assets/w_queen.png");
    texPieces[Constants::ChessPieces::WHITE_KING[0]] = LoadTexture("assets/w_king.png");

    texPieces[Constants::ChessPieces::BLACK_PAWN[0]] = LoadTexture("assets/b_pawn.png");
    texPieces[Constants::ChessPieces::BLACK_KNIGHT[0]] = LoadTexture("assets/b_knight.png");
    texPieces[Constants::ChessPieces::BLACK_BISHOP[0]] = LoadTexture("assets/b_bishop.png");
    texPieces[Constants::ChessPieces::BLACK_ROOK[0]] = LoadTexture("assets/b_rook.png");
    texPieces[Constants::ChessPieces::BLACK_QUEEN[0]] = LoadTexture("assets/b_queen.png");
    texPieces[Constants::ChessPieces::BLACK_KING[0]] = LoadTexture("assets/b_king.png");
}

void GraphicRenderer::UnloadAssets() {
    UnloadRenderTexture(renderTarget); // Free the virtual canvas
    UnloadTexture(texBoard);
    UnloadFont(hdFont);
    for (auto& pair : texPieces) UnloadTexture(pair.second);
    texPieces.clear();
}

void GraphicRenderer::Initialize() {
    int virtualWidth = Constants::SCENE_WIDTH * CELL_W;
    int virtualHeight = Constants::SCENE_HEIGHT * CELL_H;

    // 1. Create the physical window scaled down to the preferred size
    InitWindow((int)(virtualWidth * WINDOW_SCALE), (int)(virtualHeight * WINDOW_SCALE), "Terminal Chess - HD Engine");
    SetTargetFPS(60);
    LoadAssets();

    // 2. Create the internal high-resolution canvas at original size
    renderTarget = LoadRenderTexture(virtualWidth, virtualHeight);
}

void GraphicRenderer::DrawFrame(const std::vector<std::wstring>& sceneBuffer) {
    // 1. DRAW TO THE VIRTUAL CANVAS INSTEAD OF THE SCREEN
    BeginTextureMode(renderTarget);
    ClearBackground({ 25, 25, 25, 255 });

    int boardPX = Constants::BOARD_OFFSET_X * CELL_W;
    int boardPY = Constants::BOARD_OFFSET_Y * CELL_H;
    int boardSizeW = Constants::BOARD_WIDTH * CELL_W;

    float boardScale = (float)boardSizeW / texBoard.width;
    DrawTextureEx(texBoard, { (float)boardPX, (float)boardPY }, 0.0f, boardScale, WHITE);

    float squareSize = (float)boardSizeW / 8.0f;

    for (int y = 0; y < Constants::SCENE_HEIGHT; y++) {
        for (int x = 0; x < Constants::SCENE_WIDTH; x++) {
            wchar_t c = sceneBuffer[y][x];
            if (c == L' ') continue;

            float px = (float)x * CELL_W;
            float py = (float)y * CELL_H;

            bool isInsideBoard = (x >= Constants::BOARD_OFFSET_X && x < Constants::BOARD_OFFSET_X + Constants::BOARD_WIDTH &&
                y >= Constants::BOARD_OFFSET_Y && y < Constants::BOARD_OFFSET_Y + Constants::BOARD_HEIGHT);

            if (isInsideBoard) {
                if (texPieces.find(c) != texPieces.end()) {
                    Texture2D pTex = texPieces[c];
                    float pieceScale = (squareSize * 0.85f) / pTex.width;

                    float cellCenterX = px + (CELL_W / 2.0f);
                    float cellCenterY = py + (CELL_H / 2.0f);

                    float drawX = cellCenterX - (pTex.width * pieceScale / 2.0f);
                    float drawY = cellCenterY - (pTex.height * pieceScale / 2.0f);

                    // These "Nudges" depend on your specific board.png padding
                    drawX -= 25.0f;
                    drawY -= -15.0f;

                    DrawTextureEx(pTex, { drawX, drawY }, 0.0f, pieceScale, WHITE);
                }
                else if (iswalnum(c)) {
                    float labelX = px;
                    float labelY = py;

                    if (iswdigit(c)) {
                        // NUMBERS (1-8)
                        labelX += -10.0f;
                        labelY += 5.0f;
                    }
                    else {
                        // LETTERS (A-H)
                        labelX += -25.0f;
                        labelY += 10.0f;
                    }

                    DrawTextCodepoint(hdFont, (int)c, { labelX, labelY }, 20, BLACK);
                }
                continue;
            }

            if (c == L'█') DrawRectangle((int)px, (int)py, CELL_W, CELL_H, { 120, 40, 40, 255 });
            else if (c == L'▒' || c == L'\u2592') DrawRectangle((int)px, (int)py, CELL_W, CELL_H, { 60, 60, 60, 255 });
            else {
                DrawTextCodepoint(hdFont, (int)c, { px, py }, 24, RAYWHITE);
            }
        }
    }
    EndTextureMode(); // DONE DRAWING TO VIRTUAL CANVAS


    // 2. SCALE THE VIRTUAL CANVAS TO FIT THE PHYSICAL WINDOW
    BeginDrawing();
    ClearBackground(BLACK); // Black borders if aspect ratio ever changes

    // Source rectangle (Y is negative because OpenGL loads textures upside down)
    Rectangle sourceRec = { 0.0f, 0.0f, (float)renderTarget.texture.width, (float)-renderTarget.texture.height };
    // Destination rectangle (The actual window size we created)
    Rectangle destRec = { 0.0f, 0.0f, (float)GetScreenWidth(), (float)GetScreenHeight() };

    // Draw the scaled result
    DrawTexturePro(renderTarget.texture, sourceRec, destRec, { 0.0f, 0.0f }, 0.0f, WHITE);

    EndDrawing();
}

bool GraphicRenderer::IsWindowClosed() { return WindowShouldClose(); }

void GraphicRenderer::Close() {
    UnloadAssets();
    CloseWindow();
}

bool GraphicRenderer::PollInput(std::shared_ptr<InputObject> inputObj) {
    bool enterPressed = false;
    int key = GetCharPressed();
    while (key > 0) {
        if ((key >= 32) && (key <= 125)) {
            inputObj->typeGraphicCharacter((wchar_t)toupper(key));
        }
        key = GetCharPressed();
    }
    if (IsKeyPressed(KEY_BACKSPACE)) inputObj->deleteGraphicCharacter();
    if (IsKeyPressed(KEY_ENTER)) enterPressed = true;
    return enterPressed;
}