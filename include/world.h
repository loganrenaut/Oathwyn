#ifndef WORLD_H
#define WORLD_H
#define MAX_MAP_CREATURES 16

#include "tile.h"
#include <stdbool.h>

typedef struct {
    int x;
    int y;
    int sprite_id;
    bool active;
}MapCreature;

typedef struct {
    int width;
    int height;
    MapCreature creatures[MAX_MAP_CREATURES];
    int creature_count;
    Tile *tiles;
} Map;

// Allocate a map of requested dimension
bool map_init(Map *map, int width, int height);

Tile *map_get_tile(Map *map, int x, int y);

//Return a tile or null coordinates are invalid
const Tile *map_get_tile_const(const Map *map, int x, int y);

// Release map allocated memory
void map_destroy(Map *map);

void map_generate_random(Map *map);

const char *terrain_to_string(TerrainType type);

bool map_is_walkable(const Map *map, int x, int y);

void map_fill(Map *map, TerrainType type, bool walkable);

#endif