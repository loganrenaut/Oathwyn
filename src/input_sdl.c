#include "input_sdl.h"
#include <SDL3/SDL.h>

void input_sdl_process_event(InputState *state, const SDL_Event *event) {

    if (event == NULL || state == NULL) {
        return;
    }

    if(event->type == SDL_EVENT_KEY_DOWN && !event->key.repeat) {
        switch(event->key.scancode) {
            case SDL_SCANCODE_W:
                state->up_held = true;
                state->press_sequence++;
                state->up_sequence = state->press_sequence;
                break;

            case SDL_SCANCODE_S:
                state->down_held = true;
                state->press_sequence++;
                state->down_sequence = state->press_sequence;
                break;

             case SDL_SCANCODE_A:
                state->left_held = true;
                state->press_sequence++;
                state->left_sequence = state->press_sequence;
                break;

             case SDL_SCANCODE_D:
                state->right_held = true;
                state->press_sequence++;
                state->right_sequence = state->press_sequence;
                break;

            case SDL_SCANCODE_SPACE:
                state->jump_held = true;
                state->jump_pending = true;
                break;

            case SDL_SCANCODE_E:
                state->interact_held = true;
                state->interact_pending = true;
                break;

            default: break;
        }
    }
            
    else if(event->type == SDL_EVENT_KEY_UP) {
        switch(event->key.scancode) {
            case SDL_SCANCODE_W:
                state->up_held = false;
                break;

            case SDL_SCANCODE_S:
                state->down_held = false;
                break;

            case SDL_SCANCODE_A:
                state->left_held = false;
                break;

            case SDL_SCANCODE_D:
                state->right_held = false;
                break;

            case SDL_SCANCODE_SPACE:
                state->jump_held = false;
                break;

            case SDL_SCANCODE_E:
                state->interact_held = false;
                break;

            default: 
                break;
        }
    }
}

