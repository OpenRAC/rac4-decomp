/* cflags: @divpad */
/* Ported from func_003CEDF8 in OpenRAC rac3-decomp (src/frontbin/3CEDF8.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* log: the US draft as it stands: only retail's nops before the two div.s differ (2 and 2),
   PAL and NTSC-U alike; try_in_context: the file compiles with this block. DIVS (core: no divscheck). */
/* US draft of `lod_update_blend_matrix` (rac3-uya-decomp func_003CEDF8, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: flags: the US matched it with `@ps2as` (a single-function override). */

extern f32 lod_blend_distances[];
extern s32 lod_blend_fixed_distances[];
extern f32 view_lod_distance_scale[];
extern f32 lod_blend_matrix[];
extern void mem_clear_quadword_pairs();
/* Rebuilds, from three distances scaled by a view value, their fixed-point forms and the
   coefficient matrix used to blend between them, probably for level of detail or fading. */
void lod_update_blend_matrix(void) {
    f32 *distances = lod_blend_distances;
    f32 scale = view_lod_distance_scale[0];
    f32 near_distance, near_ratio, mid_distance, far_distance, inv_near_range, inv_far_range;
    mid_distance = distances[1] * scale;
    near_distance = distances[0] * scale;
    inv_near_range = 1.0f / (near_distance - mid_distance);
    near_ratio = near_distance * inv_near_range;
    lod_blend_fixed_distances[0] = (s32)(distances[0] * 1024.0f);
    lod_blend_fixed_distances[1] = (s32)(distances[1] * 1024.0f);
    far_distance = distances[2] * scale;
    lod_blend_fixed_distances[2] = (s32)(distances[2] * 1024.0f);
    inv_far_range = 1.0f / (mid_distance - far_distance);
    mem_clear_quadword_pairs(lod_blend_matrix, 0x40);
    lod_blend_matrix[13] = mid_distance * inv_far_range;
    lod_blend_matrix[3] = near_distance;
    lod_blend_matrix[9] = near_ratio;
    lod_blend_matrix[0] = inv_near_range * 0.5f;
    lod_blend_matrix[1] = -inv_near_range;
    lod_blend_matrix[8] = mid_distance * inv_near_range * -0.5f;
    lod_blend_matrix[4] = inv_far_range * 0.5f;
    lod_blend_matrix[7] = mid_distance;
    lod_blend_matrix[5] = -inv_far_range;
    lod_blend_matrix[12] = far_distance * inv_far_range * -0.5f;
}
