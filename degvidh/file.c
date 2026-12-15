// Dependencies
#include "raylib.h"
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

// Board and option counts
#define GRID_SIZE 20
#define MAX_SNAKE_LENGTH (GRID_SIZE * GRID_SIZE)
#define RESOLUTION_COUNT 5
#define FPS_COUNT 5

// Game and screen data
typedef struct Cell {
    int x;
    int y;
} Cell;

typedef enum Screen {
    SCREEN_MENU,
    SCREEN_SETTINGS,
    SCREEN_GAME,
    SCREEN_GAME_OVER
} Screen;

typedef struct Resolution {
    int width;
    int height;
    const char *label;
} Resolution;

// Color theme
static const Color COLOR_BG = { 9, 12, 24, 255 };
static const Color COLOR_PANEL = { 18, 24, 43, 255 };
static const Color COLOR_PANEL_HOVER = { 31, 43, 70, 255 };
static const Color COLOR_CYAN = { 69, 238, 232, 255 };
static const Color COLOR_PINK = { 255, 83, 160, 255 };
static const Color COLOR_TEXT = { 236, 243, 255, 255 };
static const Color COLOR_MUTED = { 139, 157, 185, 255 };
static const Color COLOR_GRID = { 31, 42, 64, 255 };
static const Color COLOR_SNAKE = { 69, 238, 232, 255 };
static const Color COLOR_FOOD = { 255, 83, 160, 255 };

// UI drawing helpers
static void DrawCenteredText(const char *text, int y, int fontSize, Color color, int screenWidth)
{
    DrawText(text, (screenWidth - MeasureText(text, fontSize)) / 2, y, fontSize, color);
}

static bool DrawButton(Rectangle bounds, const char *label, bool accent)
{
    Vector2 mouse = GetMousePosition();
    bool hovered = CheckCollisionPointRec(mouse, bounds);
    Color fill = hovered ? COLOR_PANEL_HOVER : COLOR_PANEL;
    Color edge = accent ? COLOR_CYAN : (Color){ 62, 77, 106, 255 };

    DrawRectangleRounded(bounds, 0.18f, 8, fill);
    DrawRectangleRoundedLinesEx(bounds, 0.18f, 8, 2.0f, hovered ? COLOR_PINK : edge);

    int fontSize = 24;
    int textWidth = MeasureText(label, fontSize);
    DrawText(label,
             (int)(bounds.x + (bounds.width - textWidth) / 2),
             (int)(bounds.y + (bounds.height - fontSize) / 2),
             fontSize,
             COLOR_TEXT);

    return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// Game-state helpers
static void ResetGame(Cell snake[], int *length, int *direction, Cell *food, float *timer)
{
    *length = 3;
    *direction = 0;
    *timer = 0.0f;

    snake[0] = (Cell){ GRID_SIZE / 2, GRID_SIZE / 2 };
    snake[1] = (Cell){ GRID_SIZE / 2 - 1, GRID_SIZE / 2 };
    snake[2] = (Cell){ GRID_SIZE / 2 - 2, GRID_SIZE / 2 };

    bool occupied;
    do {
        occupied = false;
        food->x = GetRandomValue(0, GRID_SIZE - 1);
        food->y = GetRandomValue(0, GRID_SIZE - 1);
        for (int i = 0; i < *length; i++) {
            if (snake[i].x == food->x && snake[i].y == food->y) {
                occupied = true;
                break;
            }
        }
    } while (occupied);
}

static void PlaceFood(Cell *food, const Cell snake[], int length)
{
    bool occupied;
    do {
        occupied = false;
        food->x = GetRandomValue(0, GRID_SIZE - 1);
        food->y = GetRandomValue(0, GRID_SIZE - 1);
        for (int i = 0; i < length; i++) {
            if (snake[i].x == food->x && snake[i].y == food->y) {
                occupied = true;
                break;
            }
        }
    } while (occupied && length < MAX_SNAKE_LENGTH);
}

// Program entry point
int main(void)
{
    srand((unsigned int)time(NULL));

// Available window resolutions
    const Resolution resolutions[RESOLUTION_COUNT] = {
        { 800, 600, "800 x 600" },
        { 1280, 720, "1280 x 720" },
        { 1920, 1080, "1920 x 1080" },
        { 2560, 1440, "2560 x 1440" },
        { 3840, 2160, "3840 x 2160" }

    };
    int selectedResolution = 0;
    bool resolutionDropdownOpen = false;
    bool fpsDropdownOpen = false;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(resolutions[selectedResolution].width,
               resolutions[selectedResolution].height,
               "NEON SNAKE");
// Available FPS limits
    const int fpsOptions[FPS_COUNT] = { 60, 90, 120, 165, 240 };
    int selectedFps = 0;
    SetExitKey(KEY_NULL);
    SetTargetFPS(fpsOptions[selectedFps]);

// Current game state
    Screen screen = SCREEN_MENU;
    bool shouldExit = false;
    Cell snake[MAX_SNAKE_LENGTH];
    int length = 3;
    int direction = 0;
    float timer = 0.0f;
    const float moveInterval = 0.16f;
    Cell food;
    ResetGame(snake, &length, &direction, &food, &timer);

    while (!WindowShouldClose() && !shouldExit) {
        int screenWidth = GetScreenWidth();
        int screenHeight = GetScreenHeight();

// Input and game updates
        if (screen == SCREEN_GAME) {
            if (IsKeyPressed(KEY_ESCAPE)) {
                screen = SCREEN_MENU;
            }


// Input
            int requestedDirection = -1;
            if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) requestedDirection = 0;
            else if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) requestedDirection = 1;
            else if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) requestedDirection = 2;
            else if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) requestedDirection = 3;

            bool isOpposite = requestedDirection == (direction ^ 1);
            if (requestedDirection >= 0 && requestedDirection != direction && !isOpposite) {
                direction = requestedDirection;
                timer = moveInterval;
            }

            timer += GetFrameTime();
            if (timer >= moveInterval) {
                timer -= moveInterval;
                Cell newHead = snake[0];
                if (direction == 0) newHead.x++;
                if (direction == 1) newHead.x--;
                if (direction == 2) newHead.y--;
                if (direction == 3) newHead.y++;

                bool ateFood = (newHead.x == food.x && newHead.y == food.y);
                bool hit = newHead.x < 0 || newHead.x >= GRID_SIZE ||
                           newHead.y < 0 || newHead.y >= GRID_SIZE;


                int bodyLimit = ateFood ? length : length - 1;
                for (int i = 0; i < bodyLimit; i++) {
                    if (snake[i].x == newHead.x && snake[i].y == newHead.y) {
                        hit = true;
                        break;
                    }
                }

                if (hit) {
                    screen = SCREEN_GAME_OVER;
                } else {
                    if (ateFood && length < MAX_SNAKE_LENGTH) length++;
                    for (int i = length - 1; i > 0; i--) snake[i] = snake[i - 1];
                    snake[0] = newHead;
                    if (ateFood && length < MAX_SNAKE_LENGTH) PlaceFood(&food, snake, length);
                }
            }
        }

// Draw the active screen
        BeginDrawing();
        ClearBackground(COLOR_BG);

// Main menu
        if (screen == SCREEN_MENU) {
            DrawCenteredText("NEON", 92, 28, COLOR_CYAN, screenWidth);
            DrawCenteredText("SNAKE", 125, 72, COLOR_TEXT, screenWidth);
            DrawCenteredText("ARCADE   /   SOLO MODE", 205, 18, COLOR_PINK, screenWidth);
            DrawLine(0, 242, screenWidth, 242, (Color){ 42, 58, 84, 255 });

            float buttonWidth = 300.0f;
            float buttonHeight = 62.0f;
            float x = (screenWidth - buttonWidth) / 2.0f;
            float firstY = screenHeight * 0.43f;
            Rectangle playButton = { x, firstY, buttonWidth, buttonHeight };
            Rectangle settingsButton = { x, firstY + 82, buttonWidth, buttonHeight };
            Rectangle exitButton = { x, firstY + 164, buttonWidth, buttonHeight };

            if (DrawButton(playButton, "PLAY", true)) {
                ResetGame(snake, &length, &direction, &food, &timer);
                screen = SCREEN_GAME;
            }
            if (DrawButton(settingsButton, "SETTINGS", false)) screen = SCREEN_SETTINGS;
            if (DrawButton(exitButton, "EXIT", false)) shouldExit = true;

            DrawCenteredText("W A S D OR ARROW TO MOVE", screenHeight - 74, 16, COLOR_MUTED, screenWidth);

        }
// Settings dropdowns
        else if (screen == SCREEN_SETTINGS) {
            Rectangle backButton = { 32, 24, 150, 48 };
            if (DrawButton(backButton, "BACK", false) || IsKeyPressed(KEY_ESCAPE)) {
                screen = SCREEN_MENU;
                resolutionDropdownOpen = false;
                fpsDropdownOpen = false;
            }

            DrawCenteredText("SETTINGS", 78, 48, COLOR_TEXT, screenWidth);
            DrawCenteredText("DISPLAY RESOLUTION", 132, 18, COLOR_CYAN, screenWidth);
            float controlWidth = 420.0f;
            float controlX = (screenWidth - controlWidth) / 2.0f;
            Rectangle resolutionButton = { controlX, 158, controlWidth, 50 };
            if (DrawButton(resolutionButton, TextFormat("%s   v", resolutions[selectedResolution].label), resolutionDropdownOpen)) {
                resolutionDropdownOpen = !resolutionDropdownOpen;
                fpsDropdownOpen = false;
            }

            if (resolutionDropdownOpen) {
                float listY = 214.0f;
                for (int i = 0; i < RESOLUTION_COUNT; i++) {
                    Rectangle option = { controlX, listY + i * 42.0f, controlWidth, 38.0f };
                    if (DrawButton(option, resolutions[i].label, i == selectedResolution)) {
                        selectedResolution = i;
                        SetWindowSize(resolutions[i].width, resolutions[i].height);
                        resolutionDropdownOpen = false;
                    }
                }
            } else {
                DrawCenteredText("MAX FPS", 270, 18, COLOR_CYAN, screenWidth);
                Rectangle fpsButton = { controlX, 296, controlWidth, 50 };
                if (DrawButton(fpsButton, TextFormat("%d FPS   v", fpsOptions[selectedFps]), fpsDropdownOpen)) {
                    fpsDropdownOpen = !fpsDropdownOpen;
                }

                if (fpsDropdownOpen) {
                    float listY = 352.0f;
                    for (int i = 0; i < FPS_COUNT; i++) {
                        Rectangle option = { controlX, listY + i * 42.0f, controlWidth, 38.0f };
                        if (DrawButton(option, TextFormat("%d FPS", fpsOptions[i]), i == selectedFps)) {
                            selectedFps = i;
                            SetTargetFPS(fpsOptions[selectedFps]);
                            fpsDropdownOpen = false;
                        }
                    }
                }
            }
        }
// Game board and HUD
        else if (screen == SCREEN_GAME || screen == SCREEN_GAME_OVER) {
            int available = (screenHeight - 150 < screenWidth - 64) ? screenHeight - 150 : screenWidth - 64;
            if (available < 200) available = 200;
            float cellSize = (float)available / GRID_SIZE;
            float boardSize = cellSize * GRID_SIZE;
            float boardX = (screenWidth - boardSize) / 2.0f;
            float boardY = (screenHeight - boardSize) / 2.0f + 30.0f;
            Rectangle board = { boardX, boardY, boardSize, boardSize };

            DrawText("NEON SNAKE", 32, 24, 24, COLOR_CYAN);
            DrawText(TextFormat("SCORE  %02d", length - 3), 32, 58, 18, COLOR_TEXT);
            DrawText("ESC  /  MENU", screenWidth - 166, 34, 16, COLOR_MUTED);

            DrawRectangleRounded(board, 0.035f, 8, COLOR_PANEL);
            DrawRectangleRoundedLinesEx(board, 0.035f, 8, 2.0f, (Color){ 47, 68, 99, 255 });
            for (int i = 1; i < GRID_SIZE; i++) {
                float line = i * cellSize;
                DrawLineEx((Vector2){ boardX + line, boardY },
                           (Vector2){ boardX + line, boardY + boardSize }, 1.0f, COLOR_GRID);
                DrawLineEx((Vector2){ boardX, boardY + line },
                           (Vector2){ boardX + boardSize, boardY + line }, 1.0f, COLOR_GRID);
            }

            Rectangle foodRect = {
                boardX + food.x * cellSize + cellSize * 0.18f,
                boardY + food.y * cellSize + cellSize * 0.18f,
                cellSize * 0.64f,
                cellSize * 0.64f
            };
            DrawRectangleRounded(foodRect, 0.9f, 12, COLOR_FOOD);

            for (int i = length - 1; i >= 0; i--) {
                float pad = i == 0 ? cellSize * 0.08f : cellSize * 0.13f;
                Rectangle segment = {
                    boardX + snake[i].x * cellSize + pad,
                    boardY + snake[i].y * cellSize + pad,
                    cellSize - pad * 2,
                    cellSize - pad * 2
                };
                DrawRectangleRounded(segment, 0.3f, 8, i == 0 ? COLOR_TEXT : COLOR_SNAKE);
            }

// Game-over overlay and restart controls
            if (screen == SCREEN_GAME_OVER) {
                DrawRectangle(0, 0, screenWidth, screenHeight, (Color){ 4, 7, 15, 190 });
                const char *title = "GAME OVER";
                DrawText(title, (screenWidth - MeasureText(title, 48)) / 2, screenHeight / 2 - 100, 48, COLOR_PINK);
                DrawText(TextFormat("SCORE  %02d", length - 3), screenWidth / 2 - 65, screenHeight / 2 - 40, 20, COLOR_TEXT);

                Rectangle retryButton = { screenWidth / 2.0f - 145, screenHeight / 2.0f + 5, 290, 56 };
                Rectangle menuButton = { screenWidth / 2.0f - 145, screenHeight / 2.0f + 76, 290, 56 };
                bool retryClicked = DrawButton(retryButton, "PLAY AGAIN", true);
                DrawCenteredText("ENTER OR SPACE TO RETRY", screenHeight / 2 + 145, 16, COLOR_MUTED, screenWidth);
                if (retryClicked || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                    ResetGame(snake, &length, &direction, &food, &timer);
                    screen = SCREEN_GAME;
                }
                if (DrawButton(menuButton, "MAIN MENU", false)) screen = SCREEN_MENU;
            }
        }

        EndDrawing();
    }

// Cleanup
    CloseWindow();
    return 0;
}