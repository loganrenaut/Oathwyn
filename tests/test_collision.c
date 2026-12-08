#include "collision.h"
#include <assert.h>
#include <stdio.h>

int main (void) {
    Map map = {0};

    assert(map_init(&map, 5, 5));

    //Walkable tile test
    Tile *ground = map_get_tile(&map, 2, 2);
    assert(ground != NULL);

    ground->type = TERRAIN_GROUND;
    ground->walkable = true;

    assert(collision_can_move_to(&map, 2, 2));
    printf("Pass: ground is walkable\n");

    //Unwalkable tile test
    Tile *wall = map_get_tile(&map, 2, 3);
    assert(wall != NULL);

    ground->type = TERRAIN_WALL;
    ground->walkable = false;

    assert(!collision_can_move_to(&map, 2,3));
    printf("Pass: wall blocks movement\n");
    
    /* Test 3: Out-of-bounds destination */
    assert(!collision_can_move_to(&map, -1, 2));
    assert(!collision_can_move_to(&map, 5, 2));
    assert(!collision_can_move_to(&map, 2, -1));
    assert(!collision_can_move_to(&map, 2, 5));

    printf("PASS: out-of-bounds destinations block movement\n");

    /* Test 4: NULL map */
    assert(!collision_can_move_to(NULL, 2, 2));

    printf("PASS: NULL map blocks movement\n");

    map_destroy(&map);

    return 0;
}