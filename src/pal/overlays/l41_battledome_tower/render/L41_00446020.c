/* cflags: -ffast-math @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x5C];
    s32 sides;
    u8 pad60[4];
    f32 light;
    s32 color;
    u8 pad6C[0x78 - 0x6C];
    f32 radius;
    u8 pad7C[2];
    u8 round;
    u8 pad7F;
    s32 cuboid;
} HillWallVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    HillWallVars *vars;
} Moby;

typedef struct {
    vu0_q axes[3];
    vu0_q position;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    f32 u, v;
} Place;

extern Cuboid *D_00222920;
extern s32 D_002226A8[2];
extern vu0_q D_0022CE00[];
extern s32 game_frame_count;
extern vu0_q *D_00222690;
extern s32 *D_00222694;
extern f32 *D_00222698;

extern vu0_q D_L41_00386010[];
vu0_q *D_L41_00221A14 = D_L41_00386010;

extern s32 func_004535C0(void *, vu0_q *, f32, f32);
extern s32 lerp_int(s32, s32, f32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void func_0044DBE0(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);

/* The length of a vector; its root stands apart from the division behind it. */
static __inline__ f32 distance_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt_in_slot(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* Puts a point of a cuboid, given in its own axes, in the world. */
static __inline__ void put_point(vu0_q *out, vu0_q p, Cuboid *cuboid) {
    *out = vu0_turn_point(p, cuboid->axes, cuboid->position);
}

/* A number as a part of another. */
static __inline__ f32 ratio(f32 v, f32 whole) {
    return v / whole;
}

/* The z axis. */
static __inline__ vu0_q up_axis(void) {
    vu0_q r[1];

    r[0] = vu0_rotated_axis();
    return r[0];
}

/* A direction made of three numbers. */
static __inline__ vu0_q row_of(f32 x, f32 y, f32 z) {
    vu0_q xy = vu0_quad_floats(x, y);

    return vu0_join(xy, vu0_z_and_zero(z));
}

/* Puts a point, given from the middle of a cuboid, in the world. */
static __inline__ void put_beside(vu0_q *out, vu0_q p, Cuboid *cuboid) {
    *out = vu0_add_xyz(p, cuboid->position);
}

/* The matrix of a turn round an axis. */
static __inline__ void spin_matrix(vu0_q *m, vu0_q axis, f32 angle) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes;
    f32 x, y, z, s, c;
    f32 xx, yy, zz;

    x = vec_x(axis);
    y = vec_y(axis);
    z = vec_z(axis);
    xx = x * x;
    yy = y * y;
    zz = z * z;
    lanes = vu0_call_c60(angle, vf15);
    pair[0] = s = vec_x(lanes);
    pair[1] = c = vec_x(__builtin_prot3w(lanes));
    m[0] = row_of(xx + (1.0f - xx) * c, x * y * (1.0f - c) + z * s, x * z * (1.0f - c) - y * s);
    m[1] = row_of(x * y * (1.0f - c) - z * s, yy + (1.0f - yy) * c, y * z * (1.0f - c) + x * s);
    m[2] = row_of(x * z * (1.0f - c) + y * s, y * z * (1.0f - c) - x * s, zz + (1.0f - zz) * c);
}

/* Draws a glow round the edge of a field, a circle or the four sides of a cuboid: a strip that fades out upwards and one that
 * fades out downwards. It is weaker far from the camera and its texture scrolls. */
void func_L41_00446020(Moby *moby) {
    HillWallVars *vars = moby->vars;
    Cuboid *cuboid = &D_00222920[vars->cuboid];

    if (func_004535C0(D_002226A8, &moby->position, 64.0f, vars->radius) != -1) {
        f32 period = 100.0f;
        f32 scroll = (f32)(game_frame_count % 100) / period;
        f32 distance = distance_of(vu0_sub_xyz(D_0022CE00[0], moby->position)) - vars->radius;
        f32 fade;
        s32 color;
        s32 i, n, count;
        f32 step;

        if (distance < 52.0f) {
            fade = 1.0f;
        } else {
            fade = ratio(distance - 52.0f, 12.0f);
            fade = fade > 1.0f ? 1.0f : fade;
            fade = fade < 0.0f ? 0.0f : fade;
            fade = 1.0f - fade;
        }
        color = (vars->color & 0xFFFFFF) | (lerp_int(0, 0x40, vars->light * fade) << 24);
        func_0044DBE0(&D_00222690, 0x20);
        gs_set_blend_mode(&D_00222690, 0, 1, 1);
        if (vars->round != 0) {
            vu0_q m[3];
            vu0_q point;

            n = vars->sides;
            point = cuboid->axes[0];
            spin_matrix(m, up_axis(), 6.2831855f / (f32)n);
            step = 16.0f / (f32)n;
            for (i = 0; i < n; i++) {
                put_beside(&D_00222690[i * 2], point, cuboid);
                D_00222694[i * 2] = color;
                D_00222698[i * 4] = step * (f32)i + -8.0f;
                D_00222698[i * 4 + 1] = scroll;
                point = vu0_turn_self(point, m);
            }
        } else {
            n = 4;
            step = 4.0f;
            for (i = 0; i < 4; i++) {
                put_point(&D_00222690[i * 2], D_L41_00221A14[i], cuboid);
                D_00222694[i * 2] = color;
                D_00222698[i * 4] = step * (f32)i + -8.0f;
                D_00222698[i * 4 + 1] = scroll;
            }
        }
        count = (n + 1) * 2;
        D_00222690[n * 2] = D_00222690[0];
        D_00222694[n * 2] = D_00222694[0];
        *(Place *)&D_00222698[n * 4] = *(Place *)&D_00222698[n * 4 - 4];
        D_00222698[n * 4] += step;
        for (i = 0; i < n; i++) {
            vu0_q up = up_axis();

            up = vu0_scale_xyz(up, vu0_const_x(0x40400000));
            D_00222690[i * 2 + 1] = vu0_add_xyz(D_00222690[i * 2], up);
            D_00222694[i * 2 + 1] = color & 0xFFFFFF;
            D_00222698[i * 4 + 2] = D_00222698[i * 4];
            D_00222698[i * 4 + 3] = D_00222698[i * 4 + 1] + -0.4f;
        }
        D_00222690[n * 2 + 1] = D_00222690[1];
        D_00222694[n * 2 + 1] = D_00222694[1];
        *(Place *)&D_00222698[n * 4 + 2] = *(Place *)&D_00222698[n * 4 - 2];
        D_00222698[n * 4 + 2] += step;
        draw_buffers_submit(&D_00222690, count, 1, 1);
        for (i = 0; i < n; i++) {
            vu0_q up = up_axis();

            up = vu0_scale_xyz(up, vu0_const_x(0x3FC00000));
            D_00222690[i * 2 + 1] = vu0_sub_xyz(D_00222690[i * 2], up);
            D_00222694[i * 2 + 1] = color & 0xFFFFFF;
            D_00222698[i * 4 + 2] = D_00222698[i * 4];
            D_00222698[i * 4 + 3] = D_00222698[i * 4 + 1] + 0.4f;
        }
        D_00222690[n * 2 + 1] = D_00222690[1];
        D_00222694[n * 2 + 1] = D_00222694[1];
        *(Place *)&D_00222698[n * 4 + 2] = *(Place *)&D_00222698[n * 4 - 2];
        D_00222698[n * 4 + 2] += step;
        draw_buffers_submit(&D_00222690, count, 1, 1);
    }
}
