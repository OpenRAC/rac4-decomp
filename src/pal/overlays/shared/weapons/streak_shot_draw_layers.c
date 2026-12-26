#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

s32 blast_muzzle_outer_ring_color = 0;
s32 blast_muzzle_inner_ring_color = 0;
s32 streak_shot_trail_texture_id = 0;
s32 streak_shot_strip_texture_id = 0;
f32 D_00222400 = 0;
f32 D_00222404 = 0;
extern s32 rand_int_pal(s32, s32);
extern f32 rand_angle_pal(void);
extern void streak_shot_draw(u8 *, int, f32, int, int, f32, f32, int, u8 *);

/* PAL: from rac2-decomp's func_L12_004081F8 */
void streak_shot_draw_layers(u8 *a0) {
    streak_shot_draw(a0 + 0x10, blast_muzzle_outer_ring_color, D_00222400 * *(f32 *)(a0 + 0x70),
                        rand_int_pal(0x5F, 0x6F), streak_shot_trail_texture_id, rand_angle_pal(),
                        1.0f, 2, a0);
    {
        f32 size = D_00222400 * *(f32 *)(a0 + 0x70) * D_00222404;
        streak_shot_draw(a0 + 0x10, blast_muzzle_inner_ring_color, size,
                            rand_int_pal(0x6F, 0x7F), streak_shot_strip_texture_id,
                            rand_angle_pal(), 1.0f, 2, a0);
    }
}
