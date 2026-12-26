#include "common.h"
#include "names/game.h"
#include "names/levels.h"
extern s32 timer_tick(void *);
extern void moby_jump_sync_anim(void *, f32, f32, f32);
/* Action callback with a 5-tick delay: on start removes collision, then turns it back on when
   the timer ends while raising the value at +0x70 toward the class value; on end (event 4)
   restores both. Returns 1. */
s32 creature_23ff_appear_action(u8 *moby, s32 event) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    f32 f1, f0;
    switch (event) {
    case 0:
        *(s32 *)(moby + 0x98) = 0;
        *(s32 *)(pvars + 0x4AC) = 5;
        pvars[0x2B1] = 0;
        *(s32 *)(pvars + 0xF0) |= 0x80;
        break;
    case 1:
        if (timer_tick(pvars + 0x4AC) != 0) {
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
        f1 = *(f32 *)(moby + 0x70);
        f0 = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        *(f32 *)(moby + 0x70) = (f1 < f0) ? f1 + 0.005f : f0;
        moby_jump_sync_anim(moby, 0.0f, 27.0f, 31.0f);
        break;
    case 4: {
        u8 *b = *(u8 **)(moby + 0x24);
        *(s32 *)(moby + 0x98) = *(s32 *)(b + 0x10);
        *(f32 *)(moby + 0x70) = *(f32 *)(b + 0x24);
        pvars[0x2B1] = 1;
        *(s32 *)(pvars + 0x13C) = 0;
        *(s32 *)(pvars + 0xF4) |= 0x800;
        *(s32 *)(pvars + 0xF0) &= ~0x80;
        break;
    }
    }
    return 1;
}
