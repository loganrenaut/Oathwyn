#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <stdbool.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "tile.h"
#include "world.h"

#define TILE_SIZE 32
#define TERRAIN_COUNT 9
#define CREATURE_SPRITE_COUNT 4

typedef struct
{
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *terrain_textures[TERRAIN_COUNT];
    SDL_Texture *creature_textures[CREATURE_SPRITE_COUNT];
    SDL_Texture *player_texture;
    bool running;
} Graphics;

/* Initialise SDL3, la fenetre et charge toutes les textures PNG.
 * Les PNG sont lus avec fopen() (chemins relatifs a l'executable puis au
 * dossier courant) puis decodes par SDL3_image depuis la memoire :
 * SDL_IOFromFile() n'est jamais utilise. */
bool graphics_init(Graphics *gfx, const char *title, int width, int height);

/* Libere toutes les textures, le renderer, la fenetre et quitte SDL3 */
void graphics_destroy(Graphics *gfx);

/* Efface l'ecran avec une couleur RGB */
void graphics_clear(Graphics *gfx, Uint8 r, Uint8 g, Uint8 b);

/* Dessine le terrain, les creatures actives sur la carte et le joueur.
 * Une texture manquante est remplacee par un carre de couleur. */
void graphics_draw_map(Graphics *gfx, const Map *map, int player_x, int player_y);

/* Affiche le rendu a l'ecran */
void graphics_present(Graphics *gfx);

/* Affiche dans la console combien de textures ont ete chargees */
void graphics_print_summary(const Graphics *gfx);

#endif