#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern void moby_set_state(void *, s32, s32);

/* Sets a new weapon pickup's starting state: with a positive delay at vars+0x10 it enters state
   2 and waits that many seconds, otherwise it enters state 1. */
void weapon_pickup_init(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (*(s32 *)(vars + 0x10) > 0) {
        u8 flags;
        moby_set_state(moby, 2, -1);
        flags = moby[0xBE];
        if ((flags ^ 1) & 1) {
            moby[0xBE] = flags | 1;
        }
        *(s16 *)(vars + 0xC) = (f32)*(s32 *)(vars + 0x10) * 60.0f;
    } else {
        moby_set_state(moby, 1, -1);
    }
}
