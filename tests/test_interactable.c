
#include "world.h"
#include "interactable.h"

#include <assert.h>
#include <stdio.h>

int main(void)
{
    // Test 1: Initialize map and object grid.
    Map map = {0};
    WorldObjects objects = {0};

    assert(map_init(&map, 10, 5));
    assert(world_objects_init(&objects, &map));

    assert(objects.width == 10);
    assert(objects.height == 5);
    assert(objects.cells != NULL);

    printf("PASS: interactable grid initialized\n");

    // Test 2: Place a door.
    assert(world_object_place(&objects, 2, 3, WORLD_OBJECT_DOOR));

    printf("PASS: door placed\n");

    // Test 3: Retrieve the door.
    WorldObject *object = world_object_at(&objects, 2, 3);

    assert(object != NULL);
    assert(object->type == WORLD_OBJECT_DOOR);

    printf("PASS: object retrieved correctly\n");

    // Test 4: Reject duplicate placement.
    assert(!world_object_place(&objects, 2, 3, WORLD_OBJECT_CHEST));

    // The original door must remain unchanged.
    object = world_object_at(&objects, 2, 3);
    assert(object != NULL);
    assert(object->type == WORLD_OBJECT_DOOR);

    printf("PASS: duplicate placement rejected\n");

    // Test 5: Reject invalid coordinates.
    assert(!world_object_place(&objects, -1, 0, WORLD_OBJECT_DOOR));
    assert(!world_object_place(&objects, 10, 0, WORLD_OBJECT_DOOR));
    assert(world_object_at(&objects, -1, 0) == NULL);
    assert(world_object_at(&objects, 10, 0) == NULL);

    printf("PASS: invalid coordinates rejected\n");

    // Test 6: Empty positions return NULL.
    assert(world_object_at(&objects, 0, 0) == NULL);

    printf("PASS: empty positions handled correctly\n");

    // Test 7: Destroy object grid and map.
    world_objects_destroy(&objects);

    assert(objects.cells == NULL);
    assert(objects.width == 0);
    assert(objects.height == 0);

    map_destroy(&map);

    assert(map.tiles == NULL);

    printf("PASS: interactable grid destruction\n");

    puts("All interactable tests passed.");

    return 0;
}
