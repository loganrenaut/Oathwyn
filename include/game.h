#ifndef GAME_H
#define GAME_H

#include "input.h"
#include "world.h"

void game_update(const GameInput *input, Map *world, double delta_time);

#endif