/* cflags: @divpad */
/* Ported from func_003CEDF8 in OpenRAC rac3-decomp (src/frontbin/3CEDF8.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
#include "common.h"

/* log: the US draft as it stands: only retail's nops before the two div.s differ (2 and 2),
   PAL and NTSC-U alike; try_in_context: the file compiles with this block. DIVS (core: no divscheck). */
/* US draft of func_004E2B40 (rac3-uya-decomp func_003CEDF8, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: flags: the US matched it with `@ps2as` (a single-function override). */

extern f32 D_00221D10[];
extern s32 D_00221D20[];
extern f32 D_00237470[];
extern f32 D_003DA170[];
extern void func_00453630();
/* Rebuilds, from three distances scaled by a view value, their fixed-point forms and the
   coefficient matrix used to blend between them, probably for level of detail or fading. */
void func_004E2B40(void) {
    f32 *distances = D_00221D10;
    f32 scale = D_00237470[0];
    f32 near_distance, near_ratio, mid_distance, far_distance, inv_near_range, inv_far_range;
    mid_distance = distances[1] * scale;
    near_distance = distances[0] * scale;
    inv_near_range = 1.0f / (near_distance - mid_distance);
    near_ratio = near_distance * inv_near_range;
    D_00221D20[0] = (s32)(distances[0] * 1024.0f);
    D_00221D20[1] = (s32)(distances[1] * 1024.0f);
    far_distance = distances[2] * scale;
    D_00221D20[2] = (s32)(distances[2] * 1024.0f);
    inv_far_range = 1.0f / (mid_distance - far_distance);
    func_00453630(D_003DA170, 0x40);
    D_003DA170[13] = mid_distance * inv_far_range;
    D_003DA170[3] = near_distance;
    D_003DA170[9] = near_ratio;
    D_003DA170[0] = inv_near_range * 0.5f;
    D_003DA170[1] = -inv_near_range;
    D_003DA170[8] = mid_distance * inv_near_range * -0.5f;
    D_003DA170[4] = inv_far_range * 0.5f;
    D_003DA170[7] = mid_distance;
    D_003DA170[5] = -inv_far_range;
    D_003DA170[12] = far_distance * inv_far_range * -0.5f;
}
