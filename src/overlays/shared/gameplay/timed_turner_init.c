#include "common.h"
#include "names/game.h"
#include "names/levels.h"
extern void moby_set_interact_record(void *, s32, s32, s32, s32);
extern s32 moby_value_get(void *);
extern void moby_set_state(void *, s32, s32);
/* Initializes the turning moby on its first tick: clears its timers, records the start yaw and
   picks the first state from its flags. Returns 1 when it did so, 0 once set up. */
s32 timed_turner_init(u8 *moby) {
    u8 *vars;
    if (moby[0x20] != 0) {
        return 0;
    }
    vars = *(u8 **)(moby + 0xAC);
    moby_set_interact_record(moby, 5, 1, 1, 0);
    *(s16 *)(vars + 0x114) = 0;
    *(s16 *)(vars + 0x116) = 0;
    *(f32 *)(vars + 0x118) = *(f32 *)(moby + 0xF8);
    *(s32 *)(vars + 0x11C) = 0;
    *(s32 *)(vars + 0x64) = 0;
    *(f32 *)(vars + 0x120) = 1.0f;
    if (moby_value_get(moby) != 0) {
        vars[0x109] = 1;
    }
    if (vars[0x10B] != 0) {
        if (vars[0x109] != 0) {
            *(s16 *)(vars + 0x116) = (s16)((f32)*(s32 *)(vars + 0x104) * 60.0f);
            moby_set_state(moby, 2, -1);
            return 1;
        }
    } else if (vars[0x109] != 0) {
        moby_set_state(moby, 4, -1);
        return 1;
    }
    if (vars[0x10A] != 0) {
        moby_set_state(moby, 6, -1);
    } else {
        moby_set_state(moby, 5, -1);
    }
    return 1;
}
