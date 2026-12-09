#ifndef GAME_H
#define GAME_H

#include "input.h"
#include "world.h"
#include "interactable.h"
#include "avatar.h"
#include <stdbool.h>

    typedef struct {
        Avatar avatar;
        double movement_timer;
        double movement_interval;
        bool inventory_open;
        bool encounter_pending;
    } Game;

    void game_init(Game *game, int spawn_x, int spawn_y);
    void game_update(Game *game, 
        const GameInput *input, 
        const Map *world, 
        WorldObjects *objects,
        double delta_time);


#endif