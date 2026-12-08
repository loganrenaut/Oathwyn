#include "collision.h"

bool collision_can_move_to(const Map *world, int dest_x, int dest_y){
    return map_is_walkable(world, dest_x, dest_y);
}
