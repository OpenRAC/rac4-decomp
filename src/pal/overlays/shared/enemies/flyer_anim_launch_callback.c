#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 timer_tick_pal(void *);
extern void moby_jump_sync_anim(u8 *, f32, f32, f32);

// As `creature_23ff_appear_action` with the timer at +0x4C4, two more fields, and `moby_jump_sync_anim`(0, 1, 2)
// when the byte at +0x123 of the block is 6, else (0, 13, 24). Returns 1.
s32 flyer_anim_launch_callback(u8 *moby, s32 event) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    switch (event) {
    case 0:
        *(s32 *)(moby + 0x98) = 0;
        *(s32 *)(vars + 0x4C4) = 4;
        *(s32 *)(vars + 0x1E4) = 1;
        vars[0x2B1] = 0;
        *(s32 *)(vars + 0xF0) |= 0x80;
        break;
    case 1:
        if (timer_tick_pal(vars + 0x4C4) != 0) {
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
        if (*(f32 *)(moby + 0x70) < *(f32 *)(*(u8 **)(moby + 0x24) + 0x24)) {
            *(f32 *)(moby + 0x70) += 0.006f;
        } else {
            *(f32 *)(moby + 0x70) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        }
        if (vars[0x123] == 6) {
            moby_jump_sync_anim(moby, 0.0f, 1.0f, 2.0f);
        } else {
            moby_jump_sync_anim(moby, 0.0f, 13.0f, 24.0f);
        }
        break;
    case 4:
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        *(f32 *)(moby + 0x70) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        vars[0x2B1] = 1;
        *(f32 *)(vars + 0x1F4) = 1.0f;
        *(s32 *)(vars + 0xF4) |= 0x800;
        *(s32 *)(vars + 0xF0) &= ~0x80;
        *(s32 *)(vars + 0x13C) = 0;
        break;
    }
    return 1;
}
