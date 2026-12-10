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
#include "graphics.h"
#include "demo.h"


int main(void) 
{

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
    
    if(!map_init(&world, 50, 50)) {
        SDL_Log("Failed to initialize world map");
        world_objects_destroy(&objects);
        return EXIT_FAILURE;
    }

    map_generate_random(&world);
    Tile *spawn = map_get_tile(&world, 0, 0);

    if (spawn == NULL) {
        map_destroy(&world);
        return EXIT_FAILURE;
    }

    spawn->walkable = true;

    Tile *spawn_down = map_get_tile(&world, 0, 1);

    if (spawn_down == NULL) {
        map_destroy(&world);
        return EXIT_FAILURE;
    }

    spawn_down->walkable = true;

    Tile *spawn_right = map_get_tile(&world, 1, 0);

    if (spawn_right == NULL) {
        map_destroy(&world);
        return EXIT_FAILURE;
    }

    spawn_right->walkable = true;

    Tile *chest_tile = map_get_tile(&world, 0, 3);
    chest_tile->walkable = true;

    if(!world_objects_init(&objects, &world)) {
        SDL_Log("Failed to initialize interactable grid");
        map_destroy(&world);
        return EXIT_FAILURE;
    }

    if (!world_object_place(&objects, 0, 1, WORLD_OBJECT_CHEST)) {
        SDL_Log("Failed to place chest");
        world_objects_destroy(&objects);
        map_destroy(&world);
        return EXIT_FAILURE;
    }

    game_init(&game, 0, 0);

    Graphics gfx = {0};

    if (!graphics_init(&gfx, "Oathwyn", 1200, 800)) {
    fprintf(stderr, "Failed to initialize graphics.\n");

    world_objects_destroy(&objects);
    map_destroy(&world);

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

        graphics_clear(&gfx, 0, 0, 0);

        graphics_draw_map(
            &gfx,
            &world,
            game.avatar.x,
            game.avatar.y
        );

        graphics_present(&gfx);

        SDL_Delay(16);
    }

    world_objects_destroy(&objects);
    map_destroy(&world);
    graphics_destroy(&gfx);

    return EXIT_SUCCESS;
}