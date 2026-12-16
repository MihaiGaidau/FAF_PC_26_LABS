
#ifndef UNTITLED55_DRAWING_H
#define UNTITLED55_DRAWING_H

#include "game_types.h"

void DrawPipes(const GameState *state);
void DrawGame(const GameState *state);
void DrawBack(const GameState *state, Vector2 origin);
void DrawBird(const GameState *state, Vector2 origin);

#endif //UNTITLED55_DRAWING_H
