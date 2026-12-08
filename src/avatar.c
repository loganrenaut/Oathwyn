#include "avatar.h"
#include "collision.h"
#include <stdbool.h>
#include <stdio.h>

bool avatar_try_move(Avatar *avatar, const Map *map, int dx, int dy) {
    if (avatar == NULL || map == NULL) { 
        return false;
    }

    if (!((dx == 0 && (dy == -1 || dy == 1)) ||
      (dy == 0 && (dx == -1 || dx == 1))))  {
        return false;
    }

    int dest_x = avatar->x + dx;
    int dest_y = avatar->y + dy;
    
    if (!collision_can_move_to(map, dest_x, dest_y)) {
        return false;
    }

    avatar->x = dest_x;
    avatar->y = dest_y;
    

    return true;
}
