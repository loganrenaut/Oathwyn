#ifndef COLLISION_H
#define COLLISION_H

#include <stdbool.h>
#include "world.h"

bool collision_can_move_to(const Map *world, int dest_x, int dest_y);



#endif