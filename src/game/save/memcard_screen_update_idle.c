#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 memcard_state[];
extern s32 memcard_request_flags;
extern u32 is_online_game;
extern void memcard_screen_set_state(s32);

/* Dispatch according to the current mode, flags and pending state. */
void memcard_screen_update_idle(void)
{
    s32 *state = memcard_state;
    if (state[2] != 2) {
        if (is_online_game == 1 || state[0x1E4 / 4] == 0) {
            memcard_screen_set_state(4);
        } else {
            state[0x1E4 / 4] = 0;
            memcard_screen_set_state(3);
        }
    } else {
        s32 flags = memcard_request_flags;
        if (flags & 4) {
            memcard_screen_set_state(30);
        } else if (flags & 2) {
            memcard_screen_set_state(29);
        } else if (!is_online_game) {
            if (!state[0x1E4 / 4] || state[4]) {
                memcard_screen_set_state(5);
            } else if (flags & 0x200) {
                memcard_screen_set_state(28);
            }
        }
    }
}

