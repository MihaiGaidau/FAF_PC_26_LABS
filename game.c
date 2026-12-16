#include "game.h"
#include "pipes.h"
#include <stdlib.h>
#include "drawing.h"

void InitGame(GameState *state) {
    state->bird.texture = LoadTexture("assets/bird.png");
    state->pipeTex = LoadTexture("assets/pipe.png");
    state->background.texture = LoadTexture("assets/background.png");
    state->background.rectangle = (Rectangle){ 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT };

    state->pipes = NULL;
    state->pipeCount = 0;

    ResetGame(state);
}

void ResetGame(GameState *state) {
    state->bird.rect = (Rectangle){ BIRD_X, 300.0f, BIRD_WIDTH, BIRD_HEIGHT };
    state->bird.velocity = 0.0f;

    state->score = 0;
    state->speedIncrease = 0.0f;
    state->status = STATE_PLAYING;

    free(state->pipes);
    state->pipeCount = 1;
    state->pipes = malloc(state->pipeCount * sizeof(Pipe));
    if (state->pipes != NULL) {
        state->pipes[0] = CreatePipe(SCREEN_WIDTH);
    }
}

void UpdateGame(GameState *state) {
    if (state->status == STATE_PLAYING) {

        if (IsKeyPressed(KEY_P)) {
            state->status = STATE_PAUSED;
            return;
        }

        // Физика птицы
        if (state->bird.velocity < 8.0f) {
            state->bird.velocity += 0.5f;
        }
        if (IsKeyPressed(KEY_SPACE)) {
            state->bird.velocity = -8.0f;
        }
        state->bird.rect.y += state->bird.velocity;

        if (state->bird.rect.y > SCREEN_HEIGHT - BIRD_HEIGHT) {
            state->bird.rect.y = SCREEN_HEIGHT - BIRD_HEIGHT;
            state->bird.velocity = 0.0f;
        }
        if (state->bird.rect.y < 0.0f) {
            state->bird.rect.y = 0.0f;
            state->bird.velocity = 0.0f;
        }

        // Движение труб
        UpdatePipes(state);

        // Столкновения и подсчёт очков
        for (int i = 0; i < state->pipeCount; i++) {
            if (CheckCollisionRecs(state->pipes[i].top, state->bird.rect) ||
                CheckCollisionRecs(state->pipes[i].bottom, state->bird.rect)) {
                state->status = STATE_GAME_OVER;
            }
            if (state->pipes[i].top.x < BIRD_X - PIPE_WIDTH / 2.0f && !state->pipes[i].passed) {
                state->score++;
                state->pipes[i].passed = true;
                if (state->speedIncrease < 4.0f) {
                    state->speedIncrease += 0.1f;
                }
            }
        }
    } else if (state->status == STATE_PAUSED) {
        if (IsKeyPressed(KEY_P)) {
            state->status = STATE_PLAYING;
        }
    }
    else if (state->status == STATE_GAME_OVER) {
        if (IsKeyPressed(KEY_R)) {
            ResetGame(state);
        }
    }
}


void UnloadGame(GameState *state) {
    UnloadTexture(state->background.texture);
    UnloadTexture(state->pipeTex);
    UnloadTexture(state->bird.texture);
    free(state->pipes);
    state->pipes = NULL;
}