#include <SDL3/SDL.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

#include "input_sdl.h"
#include "input.h"
#include "game.h"
#include "world.h"
#include <time.h>

int main(void) 
{
    if(!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Oathwyn: SDL initialization failed: %s", SDL_GetError());
        return EXIT_FAILURE;
    }

    srand((unsigned int)time(NULL));

    Map world = {0};

    if(!map_init(&world, 20, 15)) {
        SDL_Log("Failed to initialize world map");
        SDL_Quit();
        return EXIT_FAILURE;
    }

    map_generate_random(&world);

    for (int i = 0; i < world.height; i++) {
        for (int j = 0; j < world.width; j++) {
            Tile *tile = map_get_tile(&world, j, i);
            printf("%s(%d) ", terrain_to_string(tile->type), tile->walkable); 
            
        }
        printf("\n");
    }

    SDL_Window *window = SDL_CreateWindow(
        "Oathwyn Project",
        800,
        600,
        0
    );

    if (window == NULL) {
        SDL_Log("Oathwyn: Window creation failed: %s", SDL_GetError());
        map_destroy(&world);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_Surface *surface = SDL_CreateSurface(
        400,
        200,
        SDL_PIXELFORMAT_RGBA32
    );

    if (surface == NULL) {
        SDL_Log("Error creating surface: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        map_destroy(&world);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_Surface *screen = SDL_GetWindowSurface(window);

    if(screen == NULL) {
        SDL_Log("Error getting window surface: %s", SDL_GetError());
        SDL_DestroySurface(surface);
        SDL_DestroyWindow(window);
        map_destroy(&world);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_Rect position;

    position.x = (screen->w - surface->w) / 2;
    position.y = (screen->h - surface->h) / 2;

    SDL_FillSurfaceRect(
        surface,
        NULL,
        SDL_MapSurfaceRGBA(surface, 188, 169, 101, 255)
    );

    SDL_BlitSurface(surface, NULL, screen, &position);

    if (!SDL_UpdateWindowSurface(window)) {
        SDL_Log("Error updating window surface: %s", SDL_GetError());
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
            accumulator -= FIXED_DELTA_TIME;
            game_update(&game_input, &world, FIXED_DELTA_TIME);
        }

        SDL_Delay(16);
    }

    SDL_DestroySurface(surface);
    surface = NULL;
    map_destroy(&world);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}