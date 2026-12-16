//
// Created by ilyac on 14.12.2026.
//

#ifndef UNTITLED55_PIPES_H
#define UNTITLED55_PIPES_H

#include "game_types.h"

Pipe CreatePipe(float startX);
void AddPipe(GameState *state, float startX);
void RemovePipe(GameState *state);
void UpdatePipes(GameState *state);



#endif //UNTITLED55_PIPES_H
