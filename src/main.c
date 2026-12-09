#include <SDL3/SDL.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "input_sdl.h"
#include "input.h"
#include "interactable.h"
#include "game.h"
#include "world.h"
#include "pokemon.h"
#include "demo.h"

static Uint32 terrain_color(SDL_Surface *surface, TerrainType type) {
    switch (type) {
        case TERRAIN_GROUND:
            return SDL_MapSurfaceRGBA(surface, 194, 178, 128, 255);

        case TERRAIN_GRASS:
            return SDL_MapSurfaceRGBA(surface, 70, 150, 70, 255);

        case TERRAIN_WALL:
            return SDL_MapSurfaceRGBA(surface, 100, 100, 100, 255);

        case TERRAIN_WATER:
            return SDL_MapSurfaceRGBA(surface, 50, 100, 200, 255);

        case TERRAIN_ICE:
            return SDL_MapSurfaceRGBA(surface, 180, 220, 240, 255);

        case TERRAIN_TREE:
            return SDL_MapSurfaceRGBA(surface, 30, 90, 40, 255);

        case TERRAIN_CLIFF:
            return SDL_MapSurfaceRGBA(surface, 120, 80, 50, 255);

        case TERRAIN_LAVA:
            return SDL_MapSurfaceRGBA(surface, 230, 70, 20, 255);

        case TERRAIN_FIRE:
            return SDL_MapSurfaceRGBA(surface, 255, 140, 0, 255);

        default:
            return SDL_MapSurfaceRGBA(surface, 0, 0, 0, 255);
    }
}

int main(void) 
{

    const int TILE_SIZE = 9;
    int section_size = TILE_SIZE / 3;

    if(!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Oathwyn: SDL initialization failed: %s", SDL_GetError());
        return EXIT_FAILURE;
    }

    srand((unsigned int)time(NULL));

    Map world = {0};
    WorldObjects objects = {0};
    Game game;
    Player rpg_player = {0};

    Battle battle = {0};
    bool battle_active = false;

    bool attack_pending = false;
    bool flee_pending = false;


    strcpy(rpg_player.name, "Player");
    rpg_player.money = 1000;

    Creature starter = creature_create(&SPECIES[0],5);

    if(player_add_creature(&rpg_player, starter) == 0) {
        SDL_Log("Failed to add starter creature");
        return EXIT_FAILURE;
    }

    bag_add(&rpg_player, &ITEMS[0], 3);
    bag_add(&rpg_player, &ITEMS[4], 5);

    player_print(stdout, &rpg_player);
    
    if(!map_init(&world, 70, 70)) {
        SDL_Log("Failed to initialize world map");
        world_objects_destroy(&objects);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    map_generate_random(&world);
    Tile *spawn = map_get_tile(&world, 0, 0);
    spawn->walkable = true;

    Tile *chest_tile = map_get_tile(&world, 0, 1);
    chest_tile->walkable = true;

    if(!world_objects_init(&objects, &world)) {
        SDL_Log("Failed to initialize interactable grid");
        map_destroy(&world);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    if (!world_object_place(&objects, 0, 1, WORLD_OBJECT_CHEST)) {
        SDL_Log("Failed to place chest");
        world_objects_destroy(&objects);
        map_destroy(&world);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    game_init(&game, 0, 0);
    

    SDL_Window *window = SDL_CreateWindow(
        "Oathwyn Project",
        1200,
        800,
        0
    );

    if (window == NULL) {
        SDL_Log("Oathwyn: Window creation failed: %s", SDL_GetError());
        world_objects_destroy(&objects);
        map_destroy(&world);
        SDL_Quit();
        return EXIT_FAILURE;
    }


    SDL_Surface *screen = SDL_GetWindowSurface(window);

    if (screen == NULL) {
        SDL_Log("Error getting window surface: %s", SDL_GetError());
        world_objects_destroy(&objects);
        SDL_DestroyWindow(window);
        map_destroy(&world);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    bool running = true;
    SDL_Event event;
    InputState input_state = {0};

    const double FIXED_DELTA_TIME = 1.0 / 60.0;
    double accumulator = 0.0;
    Uint64 previous_time = SDL_GetPerformanceCounter();

    while(running) {
        while(SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }

            if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat && battle_active) {
                switch (event.key.scancode)
                {
                case SDL_SCANCODE_1:
                    attack_pending = true;
                    break;
                
                case SDL_SCANCODE_2:
                    flee_pending = true;
                    break;

                default:
                    break;
                }
            }
            input_sdl_process_event(&input_state, &event);
        }

        if(!running) {
            break;
        }

        Uint64 current_time = SDL_GetPerformanceCounter();

        double elapsed_time = (double) (current_time - previous_time) 
                            / SDL_GetPerformanceFrequency();
    
        if (elapsed_time > 0.25) {
            elapsed_time = 0.25;
        }
        
        previous_time = current_time;
        accumulator += elapsed_time;

        while (accumulator >= FIXED_DELTA_TIME) {

            GameInput game_input = input_consume(&input_state);

            if (battle_active) {
                Action action = {0};
                bool action_ready = false;

                if (attack_pending) {
                    action.kind = ACTION_ATTAQUE;
                    action.index = 0;
                    action.target_index = 0;
                    action_ready = true;
                }
                else if (flee_pending) {
                    action.kind = ACTION_FUITE;
                    action.index = 0;
                    action.target_index = 0;
                    action_ready = true;
                }

                attack_pending = false;
                flee_pending = false;

                if (action_ready) {
                    battle_turn(&battle, action);

                    if(battle.result != COMBAT_EN_COURS) {
                        printf("\nBattle finished\n");

                        switch(battle.result) {
                            case COMBAT_VICTOIRE:
                            printf("Victory!\n");
                            break;

                            case COMBAT_DEFAITE:
                            printf("Defeat!\n");
                            center_heal(&rpg_player);
                            break;

                            case COMBAT_FUITE:
                            printf("You escaped!\n");
                            break;

                            case COMBAT_CAPTURE:
                            printf("Creature captured!\n");
                            break;

                            default:
                            break;
                        }
                        battle_active = false;
                    }
                }
            }
            else {
                game_update(&game, &game_input, &world, &objects, FIXED_DELTA_TIME);
                if(game.encounter_pending) {
                    Creature wild = zone_random_encounter(&ZONE);

                    battle_start_wild(&battle, & rpg_player, wild);
                    battle_active = true;

                    game.encounter_pending = false;

                    printf("\n================================\n");
                    printf("A wild %s appeared! Level %d\n",
                        wild.nickname, wild.level);
                    printf("1 - Attack\n");
                    printf("2 - Flee\n");
                    printf("================================\n");
                }
            }
            accumulator -= FIXED_DELTA_TIME;
        }

        for (int y = 0; y < world.height; y++) {
        for (int x = 0; x < world.width; x++) {

            Tile *tile = map_get_tile(&world, x, y);

            if (tile == NULL) {
                continue;
            }

            SDL_Rect tile_rect = {
                x * TILE_SIZE,
                y * TILE_SIZE,
                TILE_SIZE,
                TILE_SIZE
            };

            Uint32 color = terrain_color(screen, tile->type);

            SDL_FillSurfaceRect(screen, &tile_rect, color);
        }
    }

    SDL_Rect chest_rect = {
        0 * TILE_SIZE,
        1 * TILE_SIZE,
        TILE_SIZE,
        TILE_SIZE
    };

    Uint32 chest_color = SDL_MapSurfaceRGBA(
        screen, 220, 160, 40, 255
    );

    SDL_FillSurfaceRect(screen, &chest_rect, chest_color);

    SDL_Rect avatar_rect = {
        game.avatar.x * TILE_SIZE,
        game.avatar.y * TILE_SIZE,
        TILE_SIZE,
        TILE_SIZE
    };

    Uint32 avatar_color = SDL_MapSurfaceRGBA(
        screen, 220, 40, 40, 255
    );

    SDL_FillSurfaceRect(screen, &avatar_rect, avatar_color);

    SDL_Rect indicator = {
        game.avatar.x * TILE_SIZE,
        game.avatar.y * TILE_SIZE,
        section_size,
        section_size
    };

    switch (game.avatar.facing) 
    {
    case DIRECTION_UP:
        indicator.x += section_size;
        break;

    case DIRECTION_DOWN:
        indicator.x += section_size;
        indicator.y += TILE_SIZE - section_size;
        break;

    case DIRECTION_LEFT:
        indicator.y += section_size;
        break;

    case DIRECTION_RIGHT:
        indicator.x += TILE_SIZE - section_size;
        indicator.y += section_size;
        break;
    }

    Uint32 purple = SDL_MapSurfaceRGB(screen, 147, 51, 234);

    SDL_FillSurfaceRect(screen, &indicator, purple);

    
    if (!SDL_UpdateWindowSurface(window)) {
        SDL_Log("Error updating window surface: %s", SDL_GetError());
    }

        SDL_Delay(16);
    }

    world_objects_destroy(&objects);
    map_destroy(&world);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}