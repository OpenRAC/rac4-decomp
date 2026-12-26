#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern void toggle_object_reverse_motion(void);
extern void sound_play_moby(s32, s32, u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern void toggle_object_apply_height(u8 *);

/* Runs a two-position object: state 2 raises the progress value while the switch flag is set,
   state 4 lowers it, states 1 and 3 wait at 0 and 1. Plays a sound when it starts moving. */
void toggle_object_update(u8 *moby) {
    u8 *vars;

    if (moby[0x20] == 0) {
        toggle_object_reverse_motion();
    }

    vars = *(u8 **)(moby + 0xAC);
    switch (moby[0x20]) {
    case 1:
        if (vars[0xC] == 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2: {
        s32 first;
        u8 flags = moby[0xBE];
        if ((flags ^ 1) & 1) {
            first = 1;
            moby[0xBE] = flags | 1;
        } else {
            first = 0;
        }
        if (first != 0) {
            sound_play_moby(0, 0, moby);
        }
        if (vars[0xC] == 1) {
            moby_set_state(moby, 4, -1);
            return;
        }
        *(f32 *)(vars + 4) += 0.01f;
        if (*(f32 *)(vars + 4) >= 1.0f) {
            *(f32 *)(vars + 4) = 1.0f;
            moby_set_state(moby, 3, -1);
        }
        toggle_object_apply_height(moby);
        break;
    }
    case 3:
        if (vars[0xC] == 1) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4: {
        s32 first;
        u8 flags = moby[0xBE];
        if ((flags ^ 1) & 1) {
            first = 1;
            moby[0xBE] = flags | 1;
        } else {
            first = 0;
        }
        if (first != 0) {
            sound_play_moby(0, 0, moby);
        }
        if (vars[0xC] == 0) {
            moby_set_state(moby, 2, -1);
            return;
        }
        *(f32 *)(vars + 4) -= 0.01f;
        if (*(f32 *)(vars + 4) <= 0.0f) {
            *(f32 *)(vars + 4) = 0.0f;
            moby_set_state(moby, 1, -1);
        }
        toggle_object_apply_height(moby);
        break;
    }
    }
}
