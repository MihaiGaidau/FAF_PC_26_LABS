#include <stdio.h>
#include "raylib.h"
#include "game.h"
#include "drawing.h"

int main(void) {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Flappy Bird");
    SetTargetFPS(60);

    GameState game;
    InitGame(&game);

    while (!WindowShouldClose()) {
        UpdateGame(&game);
        DrawGame(&game);
    }

    UnloadGame(&game);
    CloseWindow();

    printf("Your score is %d.\n", game.score);
    return 0;
}
