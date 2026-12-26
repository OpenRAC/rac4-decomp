#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 angle_distance(f32, f32);
extern void moby_set_state(void *, s32, s32);

/* Turns the platform upright (angle 0). Returns 1 while it still has to turn, else 0 and marks
   it done. */
s32 platform_flip_upright(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    if (vars[0x105] != 0) return 0;
    if (*((u8 *)moby + 0x20) == 9) return 1;
    if (angle_distance(*(f32 *)((u8 *)moby + 0xF0), 0.0f) > 0.017453292f) {
        moby_set_state(moby, 9, -1);
        return 1;
    }
    vars[0x105] = 1;
    return 0;
}
