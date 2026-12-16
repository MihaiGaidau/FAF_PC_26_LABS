#include "pipes.h"
#include <stdlib.h>
#include <string.h>

Pipe CreatePipe(float startX) {
    Pipe p;
    float topHeight = GetRandomValue(60.0f, SCREEN_HEIGHT - PIPE_GAP - 60.f );
    p.top.x = startX;
    p.top.y = 0.0f;
    p.top.width = PIPE_WIDTH;
    p.top.height = topHeight;

    float bottomY = topHeight + PIPE_GAP;
    p.bottom.x = startX;
    p.bottom.y = bottomY;
    p.bottom.width = PIPE_WIDTH;
    p.bottom.height = SCREEN_HEIGHT - bottomY;

    p.passed = false;
    return p;
}

void AddPipe(GameState *state, float startX) {
    state->pipeCount += 1;
    Pipe *temp = realloc(state->pipes, state->pipeCount * sizeof(Pipe));
    if (temp != NULL) {
        state->pipes = temp; // Обновляем главный указатель на весь массив
        (state->pipes)[(*state).pipeCount - 1] = CreatePipe(startX); // В последнюю ячейку кладём новую трубу
    }
}

void RemovePipe(GameState *state) {
    if (state->pipeCount <= 0) return;

    state->pipeCount -= 1;
    memmove(state->pipes, state->pipes + 1, state->pipeCount * sizeof(Pipe));
    Pipe *temp = realloc(state->pipes, state->pipeCount * sizeof(Pipe));
    if (temp != NULL) {
        state->pipes = temp;
    }

}

void UpdatePipes( GameState *state) {
    float speed = SPEED + (*state).speedIncrease;

    for (int i = 0; i < state->pipeCount; i++) {
        state->pipes[i].top.x -= speed;
        state->pipes[i].bottom.x -= speed;
    }

    if (state->pipeCount == 0 || (*state).pipes[(*state).pipeCount - 1].top.x <= SCREEN_WIDTH - PIPES_SPACING) {
        AddPipe(state, SCREEN_WIDTH);
    }

    if ((state->pipes)[0].top.x + PIPE_WIDTH < 0) {
        RemovePipe(state);
    }

}
