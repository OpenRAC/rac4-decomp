#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 timer_tick(void *);
extern void moby_jump_sync_anim(void *, f32, f32, f32);

/* State handler of an NPC appearing: collision is off at first while the scale grows to 1.25
   times the class scale; leaving the state restores it. Event 0 enters, 1 updates, 4 leaves.
   Returns 1. */
s32 npc_appear_state_handler(u8 *moby, s32 event) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    f32 f2;
    f32 f0;
    u8 *moby_class;
    switch (event) {
    case 0:
        *(s32 *)(moby + 0x98) = 0;
        *(s32 *)(vars + 0x4AC) = 5;
        vars[0x2B1] = 0;
        *(s32 *)(vars + 0xF0) |= 0x80;
        break;
    case 1:
        if (timer_tick(vars + 0x4AC) != 0) {
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
        f2 = *(f32 *)(moby + 0x70);
        f0 = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f;
        if (f2 < f0) {
            *(f32 *)(moby + 0x70) = f2 + 0.005f;
        } else {
            *(f32 *)(moby + 0x70) = f0;
        }
        moby_jump_sync_anim(moby, 0.0f, 19.0f, 31.0f);
        break;
    case 4:
        moby_class = *(u8 **)(moby + 0x24);
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
        *(f32 *)(moby + 0x70) = *(f32 *)(moby_class + 0x24) * 1.25f;
        vars[0x2B1] = 1;
        *(s32 *)(vars + 0x13C) = 0;
        *(s32 *)(vars + 0xF4) |= 0x800;
        *(s32 *)(vars + 0xF0) &= ~0x80;
        break;
    }
    return 1;
}
