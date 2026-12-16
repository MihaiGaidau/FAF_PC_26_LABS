//
// Created by ilyac on 14.12.2026.
//

#ifndef UNTITLED55_GAME_TYPES_H
#define UNTITLED55_GAME_TYPES_H


#include <stdbool.h>
#include "raylib.h"

#define PIPE_WIDTH 100.0f
#define PIPE_GAP 230.0f
#define SPEED 4.0f
#define PIPES_SPACING 350.0f

#define SCREEN_HEIGHT 600
#define SCREEN_WIDTH 1300

#define BIRD_X 200.0f
#define BIRD_HEIGHT 60.0f
#define BIRD_WIDTH 60.0f

typedef enum {
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_GAME_OVER
} GameStatus;

typedef struct {
    Rectangle rectangle;
    Texture2D texture;
} Background;

typedef struct {
    Rectangle top;
    Rectangle bottom;
    bool passed;
} Pipe;

typedef struct {
    Rectangle rect;
    float velocity;
    Texture2D texture;
} Bird;

typedef struct {
    GameStatus status;
    Bird bird;
    Background background;

    Pipe *pipes;
    int pipeCount;
    Texture2D pipeTex;

    int score;
    float speedIncrease;
} GameState;

#endif //UNTITLED55_GAME_TYPES_H
