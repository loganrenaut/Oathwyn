
#include "interactable.h"

#include <stdlib.h>
#include <stdint.h>

bool world_objects_init(WorldObjects *objects, const Map *map)
{
    if (objects == NULL || map == NULL ||
        map->width <= 0 || map->height <= 0) {
        return false;
    }

    objects->width = 0;
    objects->height = 0;
    objects->cells = NULL;

    size_t width = (size_t)map->width;
    size_t height = (size_t)map->height;

    if (width > SIZE_MAX / sizeof(WorldObject) / height) {
        return false;
    }

    WorldObject *cells = calloc(
        width * height,
        sizeof(WorldObject)
    );

    if (cells == NULL) {
        return false;
    }

    objects->width = map->width;
    objects->height = map->height;
    objects->cells = cells;

    return true;
}

void world_objects_destroy(WorldObjects *objects)
{
    if (objects == NULL) {
        return;
    }

    free(objects->cells);

    objects->cells = NULL;
    objects->width = 0;
    objects->height = 0;
}

bool world_object_place(
    WorldObjects *objects,
    int x,
    int y,
    WorldObjectType type
) {
    if (objects == NULL || objects->cells == NULL ||
        x < 0 || y < 0 ||
        x >= objects->width || y >= objects->height ||
        type == WORLD_OBJECT_NONE) {
        return false;
    }

    size_t index = (size_t)y * (size_t)objects->width + (size_t)x;

    if (objects->cells[index].type != WORLD_OBJECT_NONE) {
        return false;
    }

    objects->cells[index].type = type;

    return true;
}

WorldObject *world_object_at(
    WorldObjects *objects,
    int x,
    int y
) {
    if (objects == NULL || objects->cells == NULL ||
        x < 0 || y < 0 ||
        x >= objects->width || y >= objects->height) {
        return NULL;
    }

    size_t index = (size_t)y * (size_t)objects->width + (size_t)x;

    if (objects->cells[index].type == WORLD_OBJECT_NONE) {
        return NULL;
    }

    return &objects->cells[index];
}

