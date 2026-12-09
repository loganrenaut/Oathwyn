#include "world.h"

#include <stdint.h>
#include <stdlib.h>

const char *terrain_to_string(TerrainType type) {
    switch(type) {
        case TERRAIN_GROUND: return "Gr";
        case TERRAIN_GRASS:  return "Gs";
        case TERRAIN_WALL:   return "Wa";
        case TERRAIN_WATER:  return "Wt";
        case TERRAIN_ICE:    return "Ic";
        case TERRAIN_TREE:   return "Tr";
        case TERRAIN_CLIFF:  return "Cl";
        case TERRAIN_LAVA:   return "Lv";
        case TERRAIN_FIRE:   return "Fi";
        default:             return "??";
    }
}

bool map_init(Map *map, int width, int height) {

    if (map == NULL) return false;

    map->width = 0;
    map->height = 0;
    map->tiles = NULL;
    map->creature_count = 0;

    if (width <= 0 || height <= 0) return false;

    size_t w = (size_t) width;
    size_t h = (size_t) height;

    // prevent integer overflow when calculating memory allocation size
    if (w > SIZE_MAX / sizeof(Tile) / h) return false;

    Tile *tiles = calloc(w * h, sizeof(Tile));

    if (tiles == NULL) return false;

    map->width = width;
    map->height = height;
    map->tiles = tiles;

    return true;
}

Tile *map_get_tile(Map *map, int x, int y) {
    if(map == NULL || map->tiles == NULL) {
        return NULL; 
    }

    if (x < 0 || 
        y < 0 ||
        x >= map->width ||
        y >= map->height) {
            return NULL;
    }
    
    size_t index = (size_t)y * (size_t)map->width + (size_t)x;

    return &map->tiles[index];
}

const Tile *map_get_tile_const(const Map *map, int x, int y) {

    if(map == NULL || map->tiles == NULL) {return NULL;}

    if (x < 0 || 
        y < 0 || 
        x >= map->width || 
        y >= map->height) {return NULL;}
    
    size_t index = (size_t)y * (size_t)map->width + (size_t)x;

    return &map->tiles[index];
}

void map_generate_random(Map *map){
    if( map == NULL || map->tiles == NULL) {
        return;
    }

    for(int i = 0; i < map->height; i++) {
        for(int j = 0; j < map->width; j++) {

            Tile *tile = map_get_tile(map, j, i);
            int random_number = rand() % 100;
            
            if (tile == NULL) {
                return;
            }

            if(random_number < 50) {
                tile->type = TERRAIN_GROUND;
                tile->walkable = true;
            }
            else if (random_number < 75) {
                tile->type = TERRAIN_GRASS;
                tile->walkable = true;
            }
            else if (random_number < 85) {
                tile->type = TERRAIN_TREE;
                tile->walkable = false;
            }
            else if (random_number < 93) {
                tile->type = TERRAIN_WATER;
                tile->walkable = false;
            }
            else {
                tile->type = TERRAIN_WALL;
                tile->walkable = false;
            }
        }
    }
}

bool map_is_walkable(const Map *map, int x, int y) {
    const Tile *tile = map_get_tile_const(map, x, y);

    if (tile == NULL) {
        return false;
    }

    return tile->walkable;
}

void map_destroy(Map *map) {
    if (map == NULL) return;

    free(map->tiles);

    map->tiles = NULL;
    map->width = 0;
    map->height = 0;
}
