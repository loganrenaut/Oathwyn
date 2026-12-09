#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "graphics.h"

#define ASSET_MAX_PATH 1024
#define ASSET_MAX_BYTES (64L * 1024L * 1024L)

/* TERRAIN_COUNT doit suivre l'enum TerrainType de tile.h */
_Static_assert(TERRAIN_COUNT == TERRAIN_FIRE + 1,
               "TERRAIN_COUNT ne correspond plus a TerrainType (tile.h)");

/* ------------------------------------------------------------------ */
/*  Lecture des fichiers : fopen() uniquement (pas de SDL_IOFromFile)  */
/* ------------------------------------------------------------------ */

/* Lit un fichier entier en memoire. Retourne NULL s'il est illisible. */
static unsigned char *read_whole_file(const char *path, size_t *out_size)
{
    FILE *file = fopen(path, "rb");
    if (file == NULL)
    {
        return NULL;
    }

    if (fseek(file, 0, SEEK_END) != 0)
    {
        fclose(file);
        return NULL;
    }

    long file_size = ftell(file);
    if (file_size <= 0 || file_size > ASSET_MAX_BYTES || fseek(file, 0, SEEK_SET) != 0)
    {
        fclose(file);
        return NULL;
    }

    unsigned char *buffer = (unsigned char *)malloc((size_t)file_size);
    if (buffer == NULL)
    {
        fclose(file);
        return NULL;
    }

    size_t bytes_read = fread(buffer, 1, (size_t)file_size, file);
    fclose(file);

    if (bytes_read != (size_t)file_size)
    {
        free(buffer);
        return NULL;
    }

    *out_size = (size_t)file_size;
    return buffer;
}

/* Cherche rel_path (ex. "assets/ground.png") dans :
 *   1. le dossier de l'executable, puis ../ et ../../ (build/, bin/...)
 *   2. le dossier courant, puis ../ et ../../
 * Retourne le contenu du fichier (a liberer avec free) ou NULL. */
static unsigned char *find_and_read_asset(const char *rel_path, size_t *out_size,
                                          char *out_path, size_t out_path_size)
{
    static const char *const up_dirs[3] = {"", "../", "../../"};
    const char *roots[2] = {SDL_GetBasePath(), ""};

    for (int r = 0; r < 2; r++)
    {
        if (roots[r] == NULL)
        {
            continue;
        }

        for (int u = 0; u < 3; u++)
        {
            snprintf(out_path, out_path_size, "%s%s%s", roots[r], up_dirs[u], rel_path);
            unsigned char *data = read_whole_file(out_path, out_size);
            if (data != NULL)
            {
                return data;
            }
        }
    }

    snprintf(out_path, out_path_size, "%s", rel_path);
    return NULL;
}

/* Charge un PNG : fopen() -> memoire -> SDL_IOFromConstMem() -> IMG_LoadTexture_IO().
 * Retourne NULL si le fichier est absent ou invalide (repli par couleur). */
static SDL_Texture *load_png_texture(SDL_Renderer *renderer, const char *rel_path)
{
    static const unsigned char png_signature[8] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};

    char resolved_path[ASSET_MAX_PATH];
    size_t size = 0;
    unsigned char *data = find_and_read_asset(rel_path, &size, resolved_path, sizeof(resolved_path));
    if (data == NULL)
    {
        fprintf(stderr, "Texture absente : %s -> repli par couleur\n", rel_path);
        return NULL;
    }

    if (size < sizeof(png_signature) || memcmp(data, png_signature, sizeof(png_signature)) != 0)
    {
        fprintf(stderr, "Texture invalide (ce n'est pas un PNG) : %s\n", resolved_path);
        free(data);
        return NULL;
    }

    SDL_IOStream *io = SDL_IOFromConstMem(data, size);
    if (io == NULL)
    {
        fprintf(stderr, "Erreur SDL_IOFromConstMem (%s) : %s\n", resolved_path, SDL_GetError());
        free(data);
        return NULL;
    }

    /* closeio = true : le flux est ferme par SDL3_image avant le retour,
     * on peut donc liberer le tampon juste apres. */
    SDL_Texture *texture = IMG_LoadTexture_IO(renderer, io, true);
    free(data);

    if (texture == NULL)
    {
        fprintf(stderr, "Erreur IMG_LoadTexture_IO (%s) : %s\n", resolved_path, SDL_GetError());
        return NULL;
    }

    /* Pixel-art net + transparence correcte */
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
    return texture;
}

static void load_assets(Graphics *gfx)
{
    const char *terrain_paths[TERRAIN_COUNT] = {
        [TERRAIN_GROUND] = "assets/ground.png",
        [TERRAIN_GRASS] = "assets/grass.png",
        [TERRAIN_WALL] = "assets/wall.png",
        [TERRAIN_WATER] = "assets/water.png",
        [TERRAIN_ICE] = "assets/ice.png",
        [TERRAIN_TREE] = "assets/tree.png",
        [TERRAIN_CLIFF] = "assets/cliff.png",
        [TERRAIN_LAVA] = "assets/lava.png",
        [TERRAIN_FIRE] = "assets/fire.png"};

    for (int i = 0; i < TERRAIN_COUNT; i++)
    {
        gfx->terrain_textures[i] = load_png_texture(gfx->renderer, terrain_paths[i]);
    }

    const char *creature_paths[CREATURE_SPRITE_COUNT] = {
        "assets/creature_0.png",
        "assets/creature_1.png",
        "assets/creature_2.png",
        "assets/creature_3.png"};

    for (int i = 0; i < CREATURE_SPRITE_COUNT; i++)
    {
        gfx->creature_textures[i] = load_png_texture(gfx->renderer, creature_paths[i]);
    }

    gfx->player_texture = load_png_texture(gfx->renderer, "assets/player.png");
}

void graphics_print_summary(const Graphics *gfx)
{
    if (gfx == NULL)
    {
        return;
    }

    int terrains = 0;
    for (int i = 0; i < TERRAIN_COUNT; i++)
    {
        if (gfx->terrain_textures[i] != NULL)
        {
            terrains++;
        }
    }

    int creatures = 0;
    for (int i = 0; i < CREATURE_SPRITE_COUNT; i++)
    {
        if (gfx->creature_textures[i] != NULL)
        {
            creatures++;
        }
    }

    printf("Textures chargees : terrains %d/%d, creatures %d/%d, joueur %d/1\n",
           terrains, TERRAIN_COUNT, creatures, CREATURE_SPRITE_COUNT,
           gfx->player_texture != NULL ? 1 : 0);
}

/* ------------------------------------------------------------------ */
/*  Cycle de vie                                                       */
/* ------------------------------------------------------------------ */

bool graphics_init(Graphics *gfx, const char *title, int width, int height)
{
    if (gfx == NULL)
    {
        return false;
    }

    memset(gfx, 0, sizeof(Graphics));

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        fprintf(stderr, "Erreur SDL_Init : %s\n", SDL_GetError());
        return false;
    }

    if (!SDL_CreateWindowAndRenderer(title, width, height, 0, &gfx->window, &gfx->renderer))
    {
        fprintf(stderr, "Erreur fenetre/renderer : %s\n", SDL_GetError());
        SDL_Quit();
        return false;
    }

    SDL_SetRenderDrawBlendMode(gfx->renderer, SDL_BLENDMODE_BLEND);

    load_assets(gfx);
    gfx->running = true;
    return true;
}

void graphics_destroy(Graphics *gfx)
{
    if (gfx == NULL)
    {
        return;
    }

    for (int i = 0; i < TERRAIN_COUNT; i++)
    {
        if (gfx->terrain_textures[i] != NULL)
        {
            SDL_DestroyTexture(gfx->terrain_textures[i]);
            gfx->terrain_textures[i] = NULL;
        }
    }

    for (int i = 0; i < CREATURE_SPRITE_COUNT; i++)
    {
        if (gfx->creature_textures[i] != NULL)
        {
            SDL_DestroyTexture(gfx->creature_textures[i]);
            gfx->creature_textures[i] = NULL;
        }
    }

    if (gfx->player_texture != NULL)
    {
        SDL_DestroyTexture(gfx->player_texture);
        gfx->player_texture = NULL;
    }

    if (gfx->renderer != NULL)
    {
        SDL_DestroyRenderer(gfx->renderer);
        gfx->renderer = NULL;
    }

    if (gfx->window != NULL)
    {
        SDL_DestroyWindow(gfx->window);
        gfx->window = NULL;
    }

    gfx->running = false;
    SDL_Quit();
}

void graphics_clear(Graphics *gfx, Uint8 r, Uint8 g, Uint8 b)
{
    if (gfx == NULL || gfx->renderer == NULL)
    {
        return;
    }
    SDL_SetRenderDrawColor(gfx->renderer, r, g, b, 255);
    SDL_RenderClear(gfx->renderer);
}

/* ------------------------------------------------------------------ */
/*  Dessin                                                             */
/* ------------------------------------------------------------------ */

static void set_terrain_color(SDL_Renderer *renderer, TerrainType type)
{
    switch (type)
    {
    case TERRAIN_GROUND:
        SDL_SetRenderDrawColor(renderer, 160, 120, 80, 255);
        break;
    case TERRAIN_GRASS:
        SDL_SetRenderDrawColor(renderer, 65, 152, 75, 255);
        break;
    case TERRAIN_WALL:
        SDL_SetRenderDrawColor(renderer, 90, 90, 95, 255);
        break;
    case TERRAIN_WATER:
        SDL_SetRenderDrawColor(renderer, 45, 130, 220, 255);
        break;
    case TERRAIN_ICE:
        SDL_SetRenderDrawColor(renderer, 175, 235, 250, 255);
        break;
    case TERRAIN_TREE:
        SDL_SetRenderDrawColor(renderer, 25, 95, 40, 255);
        break;
    case TERRAIN_CLIFF:
        SDL_SetRenderDrawColor(renderer, 115, 85, 60, 255);
        break;
    case TERRAIN_LAVA:
        SDL_SetRenderDrawColor(renderer, 230, 75, 20, 255);
        break;
    case TERRAIN_FIRE:
        SDL_SetRenderDrawColor(renderer, 250, 180, 30, 255);
        break;
    default:
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        break;
    }
}

/* Couleur de repli propre a chaque sprite de creature (0 a 3) */
static void set_creature_color(SDL_Renderer *renderer, int sprite_id)
{
    switch (sprite_id)
    {
    case 0:
        SDL_SetRenderDrawColor(renderer, 220, 50, 90, 255);
        break;
    case 1:
        SDL_SetRenderDrawColor(renderer, 240, 140, 40, 255);
        break;
    case 2:
        SDL_SetRenderDrawColor(renderer, 90, 200, 230, 255);
        break;
    case 3:
        SDL_SetRenderDrawColor(renderer, 170, 70, 200, 255);
        break;
    default:
        SDL_SetRenderDrawColor(renderer, 255, 0, 255, 255);
        break;
    }
}

/* Sol a dessiner sous les tuiles dont le PNG est transparent (-1 = aucun) */
static int base_terrain_under(int type)
{
    switch (type)
    {
    case TERRAIN_TREE:
    case TERRAIN_CLIFF:
        return TERRAIN_GRASS;
    case TERRAIN_FIRE:
        return TERRAIN_GROUND;
    default:
        return -1;
    }
}

/* Dessine une tuile de terrain : texture si chargee, sinon carre de couleur */
static void draw_terrain_tile(Graphics *gfx, int type, const SDL_FRect *rect)
{
    SDL_Texture *tex = NULL;
    if (type >= 0 && type < TERRAIN_COUNT)
    {
        tex = gfx->terrain_textures[type];
    }

    if (tex != NULL)
    {
        SDL_RenderTexture(gfx->renderer, tex, NULL, rect);
    }
    else
    {
        set_terrain_color(gfx->renderer, (TerrainType)type);
        SDL_RenderFillRect(gfx->renderer, rect);
    }
}

void graphics_draw_map(Graphics *gfx, const Map *map, int player_x, int player_y)
{
    if (gfx == NULL || gfx->renderer == NULL || map == NULL || map->tiles == NULL)
    {
        return;
    }

    /* 1. Tuiles de terrain */
    for (int y = 0; y < map->height; y++)
    {
        for (int x = 0; x < map->width; x++)
        {
            Tile *tile = map_get_tile((Map *)map, x, y);
            if (tile == NULL)
            {
                continue;
            }

            SDL_FRect rect = {
                (float)(x * TILE_SIZE),
                (float)(y * TILE_SIZE),
                (float)TILE_SIZE,
                (float)TILE_SIZE};

            int type = (int)tile->type;

            /* Les PNG d'arbre, de feu et de falaise sont transparents :
             * on dessine d'abord un sol dessous pour eviter le fond noir. */
            int base = base_terrain_under(type);
            if (base >= 0)
            {
                draw_terrain_tile(gfx, base, &rect);
            }
            draw_terrain_tile(gfx, type, &rect);
        }
    }

    /* 2. Creatures actives */
    for (int i = 0; i < map->creature_count && i < MAX_MAP_CREATURES; i++)
    {
        const MapCreature *c = &map->creatures[i];
        if (!c->active)
        {
            continue;
        }

        SDL_Texture *c_tex = NULL;
        if (c->sprite_id >= 0 && c->sprite_id < CREATURE_SPRITE_COUNT)
        {
            c_tex = gfx->creature_textures[c->sprite_id];
        }

        if (c_tex != NULL)
        {
            SDL_FRect c_rect = {
                (float)(c->x * TILE_SIZE),
                (float)(c->y * TILE_SIZE),
                (float)TILE_SIZE,
                (float)TILE_SIZE};
            SDL_RenderTexture(gfx->renderer, c_tex, NULL, &c_rect);
        }
        else
        {
            SDL_FRect fallback = {
                (float)(c->x * TILE_SIZE + 6),
                (float)(c->y * TILE_SIZE + 6),
                (float)(TILE_SIZE - 12),
                (float)(TILE_SIZE - 12)};
            set_creature_color(gfx->renderer, c->sprite_id);
            SDL_RenderFillRect(gfx->renderer, &fallback);
        }
    }

    /* 3. Joueur */
    if (gfx->player_texture != NULL)
    {
        SDL_FRect player = {
            (float)(player_x * TILE_SIZE),
            (float)(player_y * TILE_SIZE),
            (float)TILE_SIZE,
            (float)TILE_SIZE};
        SDL_RenderTexture(gfx->renderer, gfx->player_texture, NULL, &player);
    }
    else
    {
        SDL_FRect player = {
            (float)(player_x * TILE_SIZE + 4),
            (float)(player_y * TILE_SIZE + 4),
            (float)(TILE_SIZE - 8),
            (float)(TILE_SIZE - 8)};
        SDL_SetRenderDrawColor(gfx->renderer, 235, 235, 245, 255);
        SDL_RenderFillRect(gfx->renderer, &player);
    }
}

void graphics_present(Graphics *gfx)
{
    if (gfx == NULL || gfx->renderer == NULL)
    {
        return;
    }
    SDL_RenderPresent(gfx->renderer);
}