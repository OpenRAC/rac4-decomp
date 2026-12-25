#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern f32 D_00222B8C;
extern s32 D_00222B20;
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern vu0_q func_L01_0059EF68(u8 *, vu0_q, f32, f32, f32);
extern void func_L01_00552758(u8 *, vu0_q, vu0_q, f32, s32, s32, s32, s32);

/* Now and then, while the timer is below 0.9, spawns a puff beside the moby. The position passed in is read before it is set, as on the disc. */
void func_L01_003D2130(u8 *moby) {
    vu0_q pos[1];
    vu0_q vector;

    if (D_00222B8C < 0.9f) {
        if (rand_below(0xF) == 0) {
            vector = func_L01_0059EF68(moby, pos[0], *(f32 *)(moby + 0x70) * 0.0f, *(f32 *)(moby + 0x70) * -5.5f, *(f32 *)(moby + 0x70) * 6.75f);
            pos[0] = vector;
            vector = *(vu0_q *)(moby + 0xE0);
            func_L01_00552758((u8 *)&D_00222B20, pos[0], vector, rand_range(0.3f, 1.0f), 0x7F808080, 0x808080, 0, 0);
        }
    }
}
