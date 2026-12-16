#include "Drawing.h"
#include "game_types.h"
#include "raylib.h"

void DrawPipes(const GameState *state) {
    Vector2 origin = { 0.0f, 0.0f };
    Rectangle sourceBottom = { 0.0f, 0.0f, (float)(*state).pipeTex.width, (float)(*state).pipeTex.height };
    Rectangle sourceTop = { 0.0f, 0.0f, (float)(*state).pipeTex.width, -(float)(*state).pipeTex.height };

    for (int i = 0; i < state->pipeCount; i++) {
        DrawTexturePro(state->pipeTex, sourceBottom, state->pipes[i].bottom, origin, 0.0f, WHITE);
        DrawTexturePro(state->pipeTex, sourceTop, state->pipes[i].top, origin, 0.0f, WHITE);
    }
}
void DrawBack(const GameState *state, Vector2 origin) {
    Rectangle sourceBg = { 0.0f, 0.0f, (float)state->background.texture.width, (float)state->background.texture.height };
    DrawTexturePro(state->background.texture, sourceBg, state->background.rectangle, origin, 0.0f, WHITE);
}

void DrawBird(const GameState *state, Vector2 origin) {
    Rectangle sourceBird = { 0.0f, 0.0f, (float)state->bird.texture.width, (float)state->bird.texture.height };
    DrawTexturePro(state->bird.texture, sourceBird, state->bird.rect, origin, 0.0f, WHITE);
}

void DrawGame(const GameState *state) {
    BeginDrawing();
    ClearBackground(WHITE);

    Vector2 origin = { 0.0f, 0.0f };

    // Фон
    DrawBack(state, origin);

    // Птица
    DrawBird(state, origin);

    // Трубы
    DrawPipes(state);

    // Экран проигрыша
    if (state->status == STATE_PAUSED) {
        const char *text = TextFormat("PAUSED: Press P to continue");
        int textWidth = MeasureText(text, 40);
        DrawRectangle(250, 100, 800, 400, WHITE);
        DrawText(text, 250 + 400 - textWidth / 2, 280, 40, BLACK);
    }

    if (state->status == STATE_GAME_OVER) {
        const char *text = TextFormat("Final Score: %d; 'R' to restart", state->score);
        int textWidth = MeasureText(text, 40);
        DrawRectangle(250, 100, 800, 400, WHITE);
        DrawText(text, 250 + 400 - textWidth / 2, 280, 40, BLACK);
    }

    EndDrawing();
}
