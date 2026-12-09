#include "avatar.h"
#include "collision.h"
#include <stdbool.h>
#include <stdio.h>

bool avatar_try_move(Avatar *avatar, const Map *map, const WorldObjects *objects, int dx, int dy) {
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

    if (world_object_at((WorldObjects *)objects, dest_x, dest_y) != NULL) {
        return false;
    }
    avatar->x = dest_x;
    avatar->y = dest_y;
    

    return true;
}


void avatar_get_front_tile(const Avatar *avatar, int *target_x, int *target_y) {
    if (avatar == NULL || target_x == NULL || target_y == NULL) {
        return;
    }

    *target_x = avatar->x;
    *target_y = avatar->y;

    switch (avatar->facing) {
        case DIRECTION_UP:
        (*target_y)--;
        break;
        case DIRECTION_DOWN:
        (*target_y)++;
        break;
        case DIRECTION_LEFT:
        (*target_x)--;
        break;
        case DIRECTION_RIGHT:
        (*target_x)++;
        break;
    }
}
