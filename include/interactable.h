#ifndef INTERACTABLE_H
#define INTERACTABLE_H

#include <stdbool.h>
#include "world.h"

typedef enum {
    WORLD_OBJECT_NONE,
    WORLD_OBJECT_DOOR,
    WORLD_OBJECT_CHEST,
    WORLD_OBJECT_NPC
} WorldObjectType;

typedef struct {
    WorldObjectType type;
} WorldObject;

typedef struct {
    int width;
    int height;
    WorldObject *cells;
} WorldObjects;

bool world_objects_init(WorldObjects *objects, const Map *map);

void world_objects_destroy(WorldObjects *objects);

bool world_object_place (
    WorldObjects *objects,
    int x,
    int y,
    WorldObjectType type
);

WorldObject *world_object_at(
    WorldObjects *objects,
    int x,
    int y
    );


#endif