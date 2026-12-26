#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct State {
    u8 unknown0[8];
    s32 mode;
    u32 unknownC;
    s32 active;
    u8 unknown14[0x1D0];
    s32 pending;
} State;

extern State memcard_state_pal[];
extern s32 is_online_game;
extern u32 memcard_request_flags;
extern void memcard_screen_set_state(s32 state);

void memcard_screen_update_idle(void)
{
    u32 flags;

    if (memcard_state_pal[0].mode != 2) {
        if (is_online_game == 1 || !memcard_state_pal[0].pending) {
            memcard_screen_set_state(4);
        } else {
            memcard_state_pal[0].pending = 0;
            memcard_screen_set_state(3);
        }
    } else {
        flags = memcard_request_flags;
        if (flags & 4) {
            memcard_screen_set_state(30);
        } else if (flags & 2) {
            memcard_screen_set_state(29);
        } else if (!is_online_game) {
            if (memcard_state_pal[0].pending && memcard_state_pal[0].active) {
                memcard_state_pal[0].pending = 0;
                memcard_screen_set_state(3);
            } else if (!memcard_state_pal[0].pending) {
                memcard_screen_set_state(5);
            } else if (flags & 0x200) {
                memcard_screen_set_state(28);
            }
        }
    }
}
