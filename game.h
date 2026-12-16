#ifndef GAME_H
#define GAME_H

#include "game_types.h"

void InitGame(GameState *state);
void ResetGame(GameState *state);
void UpdateGame(GameState *state);
void UnloadGame(GameState *state);

#endif