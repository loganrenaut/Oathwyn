#include "game.h"
#include "avatar.h"
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

void game_init(Game *game, int x, int y ) {

    if (game == NULL || x < 0 || y < 0) {
        return;
    }

    game->avatar.x = x;
    game->avatar.y = y;
    game->avatar.facing = DIRECTION_DOWN;
    game->movement_interval = 0.09;
    game->movement_timer = 0.0;
    game->inventory_open = false;

}

void game_update(Game *game, const GameInput *input, const Map *world, double delta_time) {
    
    if (game == NULL || input == NULL || world == NULL || delta_time < 0.0 || !isfinite(delta_time)) {
        return;
    }

    game->movement_timer += delta_time;

    if (input->move_x == 0.0f && input->move_y == 0.0f) {
        game->movement_timer = 0.0f;
    }

    else {
        
        if (game->movement_timer >= game->movement_interval) {
            
            if (fabsf(input->move_x) > fabsf(input->move_y))
            {
                if(input->move_x > 0.0f) {
                    game->avatar.facing = DIRECTION_RIGHT;
                    avatar_try_move(&game->avatar, world, 1, 0);
                }

                else {
                    game->avatar.facing = DIRECTION_LEFT;
                    avatar_try_move(&game->avatar, world, -1, 0);
                }
            } 
            
            else {
                if (input->move_y > 0.0f){
                    game->avatar.facing = DIRECTION_DOWN;
                    avatar_try_move(&game->avatar, world, 0, 1);
                }
                
                else {
                    game->avatar.facing = DIRECTION_UP;
                    avatar_try_move(&game->avatar, world, 0, -1);
                }
            
            }
            game->movement_timer -= game->movement_interval;
        }
    }   

    if (input->interact_pressed) {
        int target_x;
        int target_y;

        avatar_get_front_tile(&game->avatar, &target_x, &target_y);

        printf("Interaction requested at (%d, %d)\n", target_x, target_y);
    }
    
}

