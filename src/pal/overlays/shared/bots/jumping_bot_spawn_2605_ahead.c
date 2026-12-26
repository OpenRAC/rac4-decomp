/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/levels.h"

extern s32 moby_2605_spawn(u8 *, vu0_q, s32, f32);

/* Calls a routine with the point one unit ahead of the moby, the byte at vars+0x28B and the
   moby's yaw, and returns its result. */
s32 jumping_bot_spawn_2605_ahead(u8 *moby) {
    s32 result;

    result = moby_2605_spawn(moby, vu0_add_xyz(*(vu0_q *)(moby + 0x10), vu0_scale_xyz(*(vu0_q *)(moby + 0xC0), vu0_scalar(0x3F800000))), *(u8 *)(*(u8 **)(moby + 0xAC) + 0x28B), *(f32 *)(moby + 0xF8));
    return result;
}
