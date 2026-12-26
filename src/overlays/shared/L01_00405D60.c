/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf10 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[4][2];
    u8 pad70[0x18];
    u64 tag;
} Quad;

typedef struct {
    vu0_q pos;
    u8 pad10[0x1C0];
    vu0_q up;
    u8 pad1E0[0x290];
} View;

extern s32 current_view;
extern u8 quad_corners[4];
extern View cameras[];
extern vu0_q refraction_quad_corners[4];
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern void gfx_draw_textured_quad(void *, Quad *, s32, s32);
extern void gs_set_register_cached(void *, s32, u64, s32);
extern void world_point_to_screen(vu0_q, f32 *, f32 *);
extern void quad_set_texture_state(Quad *, s32, s32, s32);

/* A row of a matrix from its three numbers. */
static __inline__ vu0_q row_of(f32 x, f32 y, f32 z) {
    vu0_q xy = vu0_quad_floats(x, y);

    return vu0_join(xy, vu0_z_and_zero(z));
}

/* The three rows of a roll about the first axis. */
static __inline__ void set_roll(vu0_q *m, f32 roll) {
    f32 angle[4];
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy;
    register f32 cxsy __asm__("$f2"); /* FAKEMATCH: a pin; local-alloc ranks sxsy and cxsy equal and gives $f2 to sxsy first. */
    vu0_q x, y, z;

    angle[0] = roll;
    angle[1] = 0.0f;
    angle[2] = 0.0f;
    angle[3] = 0.0f;
    /* One line: GCC then makes one word of the two zero angles. */
    vu0_lanes_xy(vu0_call_c60(angle[0], vf15), sc), sx = sc[0], cx = sc[1], vu0_lanes_xy(vu0_call_c60(angle[1], vf15), sc), sy = sc[0], cy = sc[1], vu0_lanes_xy(vu0_call_c60(angle[2], vf15), sc), sz = sc[0], cz = sc[1];
    cxsy = cx * sy;
    sxsy = sx * sy;
    x = row_of(cy * cz, cy * sz, -sy);
    y = row_of(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    z = row_of(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
    m[0] = x;
    m[1] = y;
    m[2] = z;
}

/* A row turned by three others. */
static __inline__ vu0_q turned(vu0_q v, vu0_q x, vu0_q y, vu0_q z, s32 *acc) {
    return vu0_turn_row(v, x, y, z, *acc);
}

/* A point less another one in memory. */
static __inline__ vu0_q minus(vu0_q a, const vu0_q *b) {
    return vu0_sub_xyz(a, *b);
}

/* A vector of length 1 in the same direction. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Turns a corner of the quad into the world. */
static __inline__ vu0_q turn(vu0_q v, const vu0_q *m, s32 *acc) {
    vu0_q out[1], r;

    r = vu0_turn4_acc(v, m, acc);
    out[0] = r;
    return r;
}

/* Keeps a texture place inside the picture. */
static __inline__ f32 clamp(f32 x) {
    x = x < 1.0f ? x : 1.0f;
    return x > 0.0f ? x : 0.0f;
}

/* Draws an upright quad that faces the view and shows what is behind it on the screen, which bends the picture: size,
 * a shift to the side, roll, and how much its texture shakes. With shrink the texture is taken from the inner 0.8. */
void distortion_quad_draw(vu0_q *point, s32 texture, s32 shrink, s32 unused, f32 size, f32 shift, f32 roll, f32 unused2, f32 jitter) {
    Quad quad;
    vu0_q basis[4];
    vu0_q along, side, up, center;
    s32 i, j, k, l, n;
    s32 acc;

    for (n = 3; n != -1; n--) {
    }
    quad_set_texture_state(&quad, texture, 1, 0x80);
    quad.tag = 0x800000004AUL;
    quad.color[3] = 0x80808080;
    quad.color[2] = 0x80808080;
    quad.color[1] = 0x80808080;
    quad.color[0] = 0x80808080;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    {
        vu0_q above, eye, from, upward;

        from = *point;
        above = cameras[current_view].up;
        eye = cameras[current_view].pos;
        upward = unit(above);
        center = *point;
        along = unit(minus(eye, &from));
        side = unit(vu0_cross_acc(along, upward, along, acc));
        up = vu0_cross_acc(side, along, side, acc);
    }
    basis[0] = along;
    basis[1] = side;
    basis[2] = up;
    basis[3] = center;
    if (roll != 0.0f) {
        vu0_q m[3];

        set_roll(m, roll);
        basis[0] = turned(m[0], along, side, up, &acc);
        basis[1] = turned(m[1], along, side, up, &acc);
        basis[2] = turned(m[2], along, side, up, &acc);
    }
    basis[3] = vu0_add_xyz(basis[3], vu0_scale_xyz(basis[0], vu0_float_x(shift)));
    for (i = 0; i < 4; i++) {
        quad.v[i] = vu0_scale_xyz(refraction_quad_corners[i], vu0_float_x(size));
        quad.v[i] = turn(quad.v[i], basis, &acc);
    }
    gs_set_register_cached(quad_corners, 0x47, 0x31001, 0);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    if (shrink) {
        vu0_q total = quad.v[0];
        vu0_q middle;

        for (j = 1; j < 4; j++) {
            total = vu0_add_xyz(total, quad.v[j]);
        }
        middle = vu0_scale_xyz(total, vu0_const_x(0x3E800000));
        for (k = 0; k < 4; k++) {
            vu0_q place = vu0_sub_xyz(quad.v[k], middle);

            place = vu0_scale_xyz(place, vu0_const_x(0x3F4CCCCD));
            place = vu0_add_xyz(middle, place);
            world_point_to_screen(place, &quad.uv[k][0], &quad.uv[k][1]);
            if (rand_below(1) == 0) {
                f32 low = -jitter;

                quad.uv[k][0] += rand_range(low, jitter);
                quad.uv[k][1] += rand_range(low, jitter);
            }
            quad.uv[k][0] = clamp(quad.uv[k][0]);
            quad.uv[k][1] = clamp(quad.uv[k][1]);
        }
    } else {
        for (l = 0; l < 4; l++) {
            world_point_to_screen(quad.v[l], &quad.uv[l][0], &quad.uv[l][1]);
            if (rand_below(1) == 0) {
                f32 low = -jitter;

                quad.uv[l][0] += rand_range(low, jitter);
                quad.uv[l][1] += rand_range(low, jitter);
            }
            quad.uv[l][0] = clamp(quad.uv[l][0]);
            quad.uv[l][1] = clamp(quad.uv[l][1]);
        }
    }
    quad_set_texture_state(&quad, -1, 1, 0x80);
    quad.tag = 0x8000000054UL;
    gs_set_register_cached(quad_corners, 0x47, 0x33001, 0);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    gs_set_register_cached(quad_corners, 0x47, 0x5360B, 0);
}
