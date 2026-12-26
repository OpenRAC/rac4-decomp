#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 angle_distance(f32, f32);
extern void moby_set_state(void *, s32, s32);

/* Turns the platform over (angle pi). Returns 1 while it still has to turn, else 0 and marks it
   done. */
s32 platform_flip_over(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    if (vars[0x105] != 0) return 0;
    if (*((u8 *)moby + 0x20) == 8) return 1;
    if (angle_distance(*(f32 *)((u8 *)moby + 0xF0), 3.1415927f) > 0.017453292f) {
        moby_set_state(moby, 8, -1);
        return 1;
    }
    vars[0x105] = 1;
    return 0;
}
