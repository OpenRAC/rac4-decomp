#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 timer_tick_short(void *);
extern void moby_jump_sync_anim(u8 *, f32, f32, f32);

// As `creature_23ff_appear_action`, with a 16-bit timer at +0x4A6, 0.85 times the value at +0x24 of the
// +0x24 object as the limit and `moby_jump_sync_anim`(0, 20, 32). Returns 1.
s32 trooper_grow_in_action(u8 *arg0, s32 arg1) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);

    switch (arg1) {
    case 0:
        *(s32 *)(arg0 + 0x98) = 0;
        *(s16 *)(vars + 0x4A6) = 4;
        vars[0x2B1] = 0;
        *(s32 *)(vars + 0xF0) |= 0x80;
        break;
    case 1:
        if (timer_tick_short(vars + 0x4A6) != 0) {
            *(s32 *)(arg0 + 0x98) = *(s32 *)(*(u8 **)(arg0 + 0x24) + 0x10);
        }
        if (*(f32 *)(arg0 + 0x70) < *(f32 *)(*(u8 **)(arg0 + 0x24) + 0x24) * 0.85f) {
            *(f32 *)(arg0 + 0x70) += 0.006f;
        } else {
            *(f32 *)(arg0 + 0x70) = *(f32 *)(*(u8 **)(arg0 + 0x24) + 0x24) * 0.85f;
        }
        moby_jump_sync_anim(arg0, 0.0f, 20.0f, 32.0f);
        break;
    case 4:
        *(s32 *)(arg0 + 0x98) = *(s32 *)(*(u8 **)(arg0 + 0x24) + 0x10);
        *(f32 *)(arg0 + 0x70) = *(f32 *)(*(u8 **)(arg0 + 0x24) + 0x24) * 0.85f;
        vars[0x2B1] = 1;
        *(s32 *)(vars + 0x13C) = 0;
        *(s32 *)(vars + 0xF4) |= 0x800;
        *(s32 *)(vars + 0xF0) &= ~0x80;
        break;
    }
    return 1;
}
