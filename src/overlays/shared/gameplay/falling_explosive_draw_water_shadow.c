/* cflags: -ffast-math @divpad -G16 -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q *points;
    s32 *colors;
    f32 (*coords)[2];
} DrawContext;

typedef struct {
    u8 pad0[0xE8];
    f32 water_height;
} FallingExplosiveVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    FallingExplosiveVars *vars;
    u8 padB0[0x48];
    f32 yaw;
} Moby;

extern DrawContext quad_corners;
extern vu0_q unit_square_corners[];
extern f32 strip_texcoord_sets[][4][2];
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern u32 color_mix(u32, u32, f32);
extern f32 lerp_float(f32, f32, f32);

/* Puts a point at a height. */
static __inline__ void set_height(vu0_q *point, const f32 *z) {
    *point = vu0_set_z(*point, vu0_load_x(*z));
}

/* Moves a point up. */
static __inline__ void raise(vu0_q *point, f32 z) {
    *point = vu0_add_z(*point, vu0_lit_x(z));
}

/* Takes one of the squares of a texture. */
static __inline__ void set_coords(f32 (*table)[4][2], s32 n) {
    copy_aligned(quad_corners.coords, table[n], 0x20);
}

/* The quaternion of a turn about a unit axis, half the angle given. */
static __inline__ vu0_q turn_of(vu0_q axis, f32 half) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart_out(half, vf15);

    return vu0_sub_y_w(vu0_axis_xyz(axis, lanes), vu0_clear(), lanes);
}
/* Three axes at right angles, the first one given. */
static __inline__ void axes_of(vu0_q *m, vu0_q up, vu0_q *axis) {
    if (fabs_asm(vu0_lane_z(up)) < 0.9f) {
        m[0] = up;
        m[1] = vu0_cross_xyz(up, axis[0], up);
        m[2] = vu0_cross_xyz(m[1], m[0], m[1]);
    } else {
        vu0_q xy = vu0_xy_const(0xBF800000, 0);
        vu0_q side = vu0_join(xy, vu0_z_const(0));

        m[0] = up;
        m[1] = vu0_cross_xyz(up, side, up);
        m[2] = vu0_cross_xyz(m[1], m[0], m[1]);
    }
}

/* Makes the two side axes longer. */
static __inline__ void scale_two(vu0_q *m, f32 size) {
    m[1] = vu0_scale_xyz(m[1], vu0_float_x(size));
    m[2] = vu0_scale_xyz(m[2], vu0_float_x(size));
}

/* Turns the three axes of a matrix by a quaternion. */
static __inline__ void turn_axes(vu0_q *m, vu0_q turn) {
    s32 acc;

    m[0] = vu0_spin_acc(m[0], vu0_scale(turn, vu0_root2_x()), acc);
    m[1] = vu0_spin_acc(m[1], vu0_scale(turn, vu0_root2_x()), acc);
    m[2] = vu0_spin_acc(m[2], vu0_scale(turn, vu0_root2_x()), acc);
}

/* The matrix of a square of a size that lies at a point across the first axis. */
static __inline__ void build(vu0_q *m, vu0_q *position, vu0_q up, vu0_q turn, f32 size, vu0_q *work) {
    axes_of(m, up, work);
    scale_two(m, size);
    m[3] = vu0_set_w(*position, vu0_w_bits(0x3F800000));
    turn_axes(m, turn);
}

/* A point moved by the four rows of a matrix. */
static __inline__ void place(vu0_q *out, const vu0_q *m, vu0_q point, vu0_q *result) {
    result[0] = vu0_turn4(point, m);
    *out = result[0];
}

/* Draws an object's shadow on the water below it, fainter the farther away the water is. */
void falling_explosive_draw_water_shadow(Moby *moby) {
    vu0_q up = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0));
    FallingExplosiveVars *vars = moby->vars;

    if (!(vars->water_height > 0.0f)) {
        return;
    }
    {
        vu0_q work[1];
        vu0_q m[4];
        vu0_q position;
        vu0_q turn;
        f32 fade;
        f32 range;
        f32 size;
        s32 color;
        s32 i;

        range = 20.0f;
        fade = fabs_asm(vu0_lane_z(moby->position) - vars->water_height);
        fade /= range;
        fade = 1.0f < fade ? 1.0f : fade;
        fade = 0.0f > fade ? 0.0f : fade;
        fade = 1.0f - fade;
        gs_set_texture(&quad_corners, 0x27);
        gs_set_blend_mode(&quad_corners, 2, 1, 1);
        set_coords(strip_texcoord_sets, 3);
        color = color_mix(0x8000FFFF, 0x80000080, fade);
        quad_corners.colors[0] = color;
        quad_corners.colors[1] = color;
        quad_corners.colors[2] = color;
        quad_corners.colors[3] = color;
        size = lerp_float(4.0f, 4.0f, fade);
        position = moby->position;
        set_height(&position, &vars->water_height);
        turn = turn_of(up, moby->yaw * 0.5f);
        work[0] = vu0_rotated_axis();
        raise(&position, 0.1f);
        build(m, &position, up, turn, size, work);
        for (i = 0; i < 4; i++) {
            place(&quad_corners.points[i], m, unit_square_corners[i], work);
        }
        draw_buffers_submit_quad(&quad_corners, 1);
    }
}
