#ifndef PLAYER_H
#define PLAYER_H

#include <world.h>
#include <stdbool.h>
#include "interactable.h"

typedef enum {
    DIRECTION_UP,
    DIRECTION_DOWN,
    DIRECTION_LEFT,
    DIRECTION_RIGHT
} Direction;

typedef struct Avatar {
    int x;
    int y;
    Direction facing;
} Avatar;


bool avatar_try_move(Avatar *avatar, const Map *map, const WorldObjects *objects, int dx, int dy);

void avatar_get_front_tile(const Avatar *avatar, int *target_x, int *target_y);

#endif