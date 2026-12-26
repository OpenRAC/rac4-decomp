#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 state;
    s32 f4;
    s32 f8;
} GameStateEntry;

extern s32 pending_game_state;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 D_0021EEB4;
extern u8 *hero_list[];
extern GameStateEntry game_state_stack[];

s32 game_state __attribute__((weak)) = 0;
s32 game_state_request_arg __attribute__((weak)) = 0;
s32 game_state_request_extra_arg __attribute__((weak)) = 0;
s32 game_state_entered_flag __attribute__((weak)) = 0;
s32 game_state_stack_count __attribute__((weak)) = 0;

/* Requests a return to the previous game state from the history stack: returns 0 on success, 1
   when a request is pending or the history is empty, and -1 when a hero is not ready. */
s32 game_state_request_previous(s32 param_a, s32 param_b) {
    s32 result;
    s32 i;
    u8 *player;

    result = 0;
    if (pending_game_state != -2) {
        result = 1;
    }
    if (game_state_stack_count == 0) {
        result = 1;
    }
    for (i = 0, player = hero_list[0]; i < 10; player = hero_list[++i]) {
        if (player != NULL) {
            if (game_state == 4 || game_state == -1) {
                continue;
            }
            if (*(f32 *)(player + 0x2E20) != 0.0f) {
                continue;
            }
            if (game_state == 3) {
                continue;
            }
            if (is_online_game == 0 && D_0021EDD8 == 1 && D_0021EEB4 != 0) {
                continue;
            }
            result = -1;
        }
    }
    if (result == 0) {
        s32 top = game_state_stack_count - 1;
        game_state_request_arg = param_a;
        game_state_request_extra_arg = param_b;
        game_state_stack_count = top;
        game_state_entered_flag = 0;
        pending_game_state = *(s32 *)((u8 *)game_state_stack + top * 12);
    }
    return result;
}
