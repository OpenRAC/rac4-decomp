/* cflags: -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    f32 spin[4];
    f32 turn[4];
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[8];
    s32 owner;
} Moby;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void draw_sphere(void *, vu0_q *, s32, f32, u32, s32, s32, f32, f32);
extern f32 angle_wrap_floor(f32);
extern s32 game_frame_count;
extern s32 quad_corners;
extern s32 draw_camera;

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Draws the two rings of a pickup, one inside the other, at its place and turns them against each other a step further.
 * In state 1 they blink. */
void ring_pickup_draw(Moby *moby) {
    Vars *vars;
    vu0_q position, size;
    u32 color;

    if (moby != 0 && moby->owner != 0) {
        vars = moby->vars;
        color = 0x80204080;
        gs_set_blend_mode(&quad_corners, 1, 1, 1);
        if (moby->state == 1 && game_frame_count % 60 > 40) {
            color = 0xFF4080FF;
        }
        position = moby->position;
        size = vu0_const_x(0x3ECCCCCD);
        {
            vu0_q m[4];

            euler_basis(m, vars->spin);
            vu0_store_axis(&m[3]);
            m[0] = vu0_scale_xyz(m[0], size);
            m[1] = vu0_scale_xyz(m[1], size);
            m[2] = vu0_scale_xyz(m[2], size);
            m[3] = position;
            draw_sphere(&draw_camera, m, 13, 1.0f, color, 10, 1, 1.0f, -4.0f);
        }
        {
            vu0_q m[4];

            euler_basis(m, vars->turn);
            vu0_store_axis(&m[3]);
            m[0] = vu0_scale_xyz(m[0], size);
            m[1] = vu0_scale_xyz(m[1], size);
            m[2] = vu0_scale_xyz(m[2], size);
            m[3] = position;
            draw_sphere(&draw_camera, m, 13, 1.0f, color, 10, 1, 1.0f, -4.0f);
        }
        vars->spin[0] = angle_wrap_floor(vars->spin[0] + 0.03f);
        vars->spin[1] = angle_wrap_floor(vars->spin[1] + 0.03f);
        vars->spin[2] = angle_wrap_floor(vars->spin[2] + 0.03f);
        vars->turn[0] = angle_wrap_floor(vars->turn[0] - 0.021f);
        vars->turn[1] = angle_wrap_floor(vars->turn[1] - 0.021f);
        vars->turn[2] = angle_wrap_floor(vars->turn[2] - 0.021f);
    }
}
