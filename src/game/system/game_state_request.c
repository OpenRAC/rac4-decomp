#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct { s32 v; s32 argument; s32 extra_argument; } GameStateEntry;
extern s32 memcard_screen_get_state(u8 *);
extern s32 game_state;
extern s32 pending_game_state;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 D_0021EEB4;
extern u8 game_state_request_blocked[];
extern GameStateEntry game_state_stack[];
extern u8 *hero_list[];
s32 game_state_request_arg = 0;
s32 game_state_request_extra_arg = 0;
u8 *game_state_entered_flag = 0;
s32 game_state_stack_count = 0;

/* Requests a game state change with two parameters. It returns 0 on success, or -1 when one is
   already pending, -2 when the history is full, -3 when the state is blocked and -4 when a hero
   is not ready. With push set, the current state is saved on a history stack first. */
s32 game_state_request(s32 state, s32 push, s32 param_a, s32 param_b, u8 *result_out) {
    s32 result;
    s32 i;
    s32 n;
    u8 v;
    u8 *p;

    if (result_out != 0) {
        *result_out = 0;
    }
    result = (pending_game_state ^ -2) ? -1 : 0;
    if (push == 1) {
        if (game_state_stack_count >= 8) {
            result = -2;
        }
    }
    if (state >= 0) {
        v = game_state_request_blocked[state];
    } else {
        v = 0;
    }
    if (v != 0) {
        result = -3;
    }
    if (is_online_game != 1) {
        n = 0;
        i = 0;
        p = hero_list[0];
        while (i < 10) {
            if (p != 0 && *(f32 *)(p + 0x2E20) == 0.0f) {
                n++;
                if (game_state != 0 || memcard_screen_get_state(p) != 3) {
                    if (is_online_game != 0 || D_0021EDD8 != 1 || n >= 2 || D_0021EEB4 == 0) {
                        result = -4;
                        break;
                    }
                }
            }
            i++;
            p = hero_list[i];
        }
    }
    if (result == 0) {
        if (push == 1) {
            s32 k = game_state_stack_count;
            game_state_stack_count = k + 1;
            game_state_stack[k].v = game_state;
            game_state_stack[k].argument = game_state_request_arg;
            game_state_stack[k].extra_argument = game_state_request_extra_arg;
        }
        pending_game_state = state;
        game_state_request_arg = param_a;
        game_state_request_extra_arg = param_b;
        game_state_entered_flag = result_out;
    }
    return result;
}
