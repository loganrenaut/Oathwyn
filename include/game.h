#ifndef GAME_H
#define GAME_H

#include "input.h"
#include "world.h"
#include "avatar.h"

typedef struct {
    Avatar avatar;
    double movement_timer;
    double movement_interval;
} Game;

void game_init(Game *game, int spawn_x, int spawn_y);
void game_update(Game *game, const GameInput *input, const Map *world, double delta_time);


#endif