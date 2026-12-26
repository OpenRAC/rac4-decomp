/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_13.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    f32 u;
    f32 v;
} Spot;

typedef struct {
    u8 pad0[0x24];
    f32 height;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern s32 game_frame_count;
extern vu0_q *quad_corners;
extern u32 *quad_colors;
extern f32 *D_00222718;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);

/* The sine and cosine of an angle as lanes. */
/* The rotation matrix of three angles. */
static __inline__ void euler_rows(vu0_q *rows, const f32 *angle) {
    vu0_q xy, lanes, second;
    f32 sc[2];
    vu0_q vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = vu0_call_c60_vf(angle[0], vf15); second = vu0_call_c60_vf(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    sc[0] = vec_x(second);
    sc[1] = vec_x(__builtin_prot3w(second));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60_vf(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    rows[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    rows[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    rows[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* Sets four floats. */
static __inline__ void set4(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

/* Draws a tube of energy around an object in three passes: a dark one whose picture moves round it, a faint one that moves the
 * other way, and a last one without a picture of its own. */
void lift_energy_tube_draw(Moby *moby) {
    f32 angles[4];
    vu0_q rows[3];
    vu0_q top, bottom, center, place, xy;
    f32 start, turn, high;
    s32 i, left;
    s32 period = 180;
    f32 step, tall;

    left = game_frame_count % period;
    tall = 4.0f;
    step = 0.041666668f;
    xy = vu0_pair_const_q(0x402CCCCD, 0);
    top = vu0_join(xy, vu0_pair_const_q(0, 0x3F800000));
    bottom = vu0_join(xy, vu0_load_pair(moby->vars->height, 0));
    place = moby->position;
    set4(angles, 0, 0, 0.2617994f, 0);
    euler_rows(rows, angles);
    start = (f32)left / (f32)period;
    turn = start;
    high = start + tall;
    quad_corners[0] = vu0_add_xyz(top, place);
    quad_colors[0] = 0x30000000;
    D_00222718[0] = turn;
    D_00222718[1] = 0.0f;
    quad_corners[1] = vu0_add_xyz(bottom, place);
    quad_colors[1] = 0x30000000;
    D_00222718[2] = turn;
    D_00222718[3] = tall;
    center = vu0_copy(place);
    for (i = 2; i < 50; i += 2) {
        top = vu0_turn_xyz(top, rows);
        bottom = vu0_turn_xyz(bottom, rows);
        turn += step;
        quad_corners[i] = vu0_add_xyz(top, center);
        quad_colors[i] = 0x30000000;
        D_00222718[i * 2] = turn;
        D_00222718[i * 2 + 1] = 0.0f;
        quad_corners[i + 1] = vu0_add_xyz(bottom, center);
        quad_colors[i + 1] = 0x30000000;
        D_00222718[i * 2 + 2] = turn;
        D_00222718[i * 2 + 3] = high;
    }
    gs_set_blend_mode(&quad_corners, 2, 1, 1);
    gs_set_texture(&quad_corners, 50);
    draw_buffers_submit(&quad_corners, i, 1, 1);
    turn = -start;
    quad_colors[0] = 0x40101010;
    D_00222718[0] = turn;
    D_00222718[1] = tall;
    quad_colors[1] = 0x40101010;
    D_00222718[2] = turn;
    D_00222718[3] = 0.0f;
    for (i = 2; i < 50; i += 2) {
        turn += step;
        quad_colors[i] = 0x40101010;
        D_00222718[i * 2] = turn;
        D_00222718[i * 2 + 1] = tall;
        quad_colors[i + 1] = 0x40101010;
        D_00222718[i * 2 + 2] = turn;
        D_00222718[i * 2 + 3] = 0.0f;
    }
    gs_set_blend_mode(&quad_corners, 0, 1, 1);
    draw_buffers_submit(&quad_corners, i, 1, 1);
    for (i = 0; i < 50; i++) {
        quad_colors[i] = 0x90000000;
    }
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    draw_buffers_submit(&quad_corners, i, 1, 1);
}
