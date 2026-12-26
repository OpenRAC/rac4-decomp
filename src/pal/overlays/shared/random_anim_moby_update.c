#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 rand_int_pal(s32, s32);
extern void moby_set_anim(void *, s32, s32, f32);
extern void func_00474368(void *, s32, s32);

// The first time (bit 0 of +0xBE not yet set), compares the byte at +0x54 with `rand_int_pal`(0, 2)
// and, if they differ, calls `moby_set_anim` with a second `rand_int_pal`(0, 2); when bit 1 of +0x55
// is set, calls func_00474368(arg0, 0, -1).
void random_anim_moby_update(u8 *arg0) {
    s32 first;
    u8 flags = arg0[0xBE];

    if ((flags ^ 1) & 1) {
        first = 1;
        arg0[0xBE] = flags | 1;
    } else {
        first = 0;
    }
    if (first != 0) {
        u8 anim = arg0[0x54];
        if (anim != rand_int_pal(0, 2)) {
            moby_set_anim(arg0, rand_int_pal(0, 2), 8, 0.0f);
        }
    }
    if (arg0[0x55] & 2) {
        func_00474368(arg0, 0, -1);
    }
}
