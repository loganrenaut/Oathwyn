#ifndef PLAYER_H
#define PLAYER_H

#include <world.h>
#include <stdbool.h>

typedef struct Avatar {
    int x;
    int y;
} Avatar;

bool avatar_try_move(Avatar *avatar, const Map *map, int dx, int dy);

#endif