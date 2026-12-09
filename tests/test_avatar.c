
#include "avatar.h"
#include "interactable.h"
#include <stdio.h>
#include <assert.h>

int main(void) {
    Map map = {0};
    Avatar jose = {0};
    WorldObjects objects = {0};

    jose.x = 24;
    jose.y = 24;

    assert(map_init(&map, 70, 70));
    assert(world_objects_init(&objects, &map));

    Tile *ground = map_get_tile(&map, 24, 25);
    assert(ground != NULL);

    ground->type = TERRAIN_GRASS;
    ground->walkable = true;

    /* Test 1: Move down onto walkable ground */
    assert(avatar_try_move(&jose, &map, &objects, 0, 1));
    assert(jose.x == 24 && jose.y == 25);

    /* Test 2: Blocked movement */
    assert(!avatar_try_move(&jose, &map, &objects, 0, 1));

    /* Test 3: Diagonal movement rejected */
    assert(!avatar_try_move(&jose, &map, &objects, 1, 1));

    /* Test 4: Invalid direction rejected */
    assert(!avatar_try_move(&jose, &map, &objects, 0, 0));

    /* Test 5: Out-of-bounds movement rejected */
    jose.x = 69;
    jose.y = 69;

    assert(!avatar_try_move(&jose, &map, &objects, 1, 0));
    assert(jose.x == 69 && jose.y == 69);

    printf("PASS: Player movement tests\n");

    world_objects_destroy(&objects);
    map_destroy(&map);

    return 0;
}
