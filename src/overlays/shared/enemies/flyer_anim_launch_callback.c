#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 timer_tick(u8 *);
extern void moby_jump_sync_anim(u8 *, f32, f32, f32);

/* Action callback with events 0 (start), 1 (each frame) and 4 (end): starts the animation after
   a short delay, raises the time scale at +0x70 and steers, then restores on end. Returns 1. */
s32 flyer_anim_launch_callback(u8 *moby, s32 event) {
    u8 *pvars = *(u8 **)(moby + 0xAC);

    switch (event) {
    case 0:
        *(s32 *)(moby + 0x98) = 0;
        *(s32 *)(pvars + 0x4C4) = 5;
        *(s32 *)(pvars + 0x1E4) = 1;
        *(u8 *)(pvars + 0x2B1) = 0;
        *(s32 *)(pvars + 0xF0) |= 0x80;
        break;
    case 1:
        if (timer_tick(pvars + 0x4C4) != 0) {
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
        if (*(f32 *)(moby + 0x70) < *(f32 *)(*(u8 **)(moby + 0x24) + 0x24)) {
            *(f32 *)(moby + 0x70) += 0.005f;
        } else {
            *(f32 *)(moby + 0x70) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        }
        if (*(u8 *)(pvars + 0x123) == 6) {
            moby_jump_sync_anim(moby, 0.0f, 1.0f, 2.0f);
        } else {
            moby_jump_sync_anim(moby, 0.0f, 13.0f, 24.0f);
        }
        break;
    case 4:
    {
        u8 *v1 = *(u8 **)(moby + 0x24);
        *(s32 *)(moby + 0x98) = *(s32 *)(v1 + 0x10);
        *(f32 *)(moby + 0x70) = *(f32 *)(v1 + 0x24);
        *(u8 *)(pvars + 0x2B1) = 1;
        *(s32 *)(pvars + 0xF4) |= 0x800;
        *(f32 *)(pvars + 0x1F4) = 1.0f;
        *(s32 *)(pvars + 0xF0) &= ~0x80;
        *(s32 *)(pvars + 0x13C) = 0;
        break;
    }
    }
    return 1;
}
