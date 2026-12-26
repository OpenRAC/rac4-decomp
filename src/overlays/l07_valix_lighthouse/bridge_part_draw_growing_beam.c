/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_07.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x14];
    f32 time;
    u8 pad18[8];
    vu0_q position;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

extern s32 D_0021EA58;
extern s32 quad_corners[2];
extern s32 D_00222428[2];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_disc_rim_band(void *, const vu0_q *, s32, s32, f32, f32, s32, f32, s32, s32);

/* Draws the beam: from its fourth second on it grows within a second to its full length, longer in one of the views. */
void bridge_part_draw_growing_beam(Moby *moby) {
    Vars *vars = moby->vars;
    f32 size = 1.0f;
    f32 length;
    vu0_q m[4], wide;

    if (vars->time <= 4.0f) {
        return;
    }
    if (vars->time < 5.0f) {
        size = vars->time - 4.0f;
    }
    length = D_0021EA58 == 3 ? 2000.0f : 1000.0f;
    length *= size;
    m[3] = vu0_copy(vu0_unit_r());
    m[2] = vu0_rotate_lanes(m[3]);
    m[1] = vu0_rotate_lanes(m[2]);
    m[0] = vu0_rotate_lanes(m[1]);
    wide = vu0_const_x(0x40800000);
    m[0] = vu0_scale_xyz(m[0], wide);
    m[1] = vu0_scale_xyz(m[1], wide);
    m[2] = vu0_scale_xyz(m[2], vu0_float_x(length));
    m[3] = vu0_add_xyz(vars->position, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0xC0000000, 0x3F800000)));
    gs_set_blend_mode(quad_corners, 1, 1, 1);
    gs_set_texture(quad_corners, 0x16);
    draw_disc_rim_band(D_00222428, m, 0xFF808080, 0xFF808080, 0.0f, 0.0f, 0x10, 1.0f, 0, 1);
}
