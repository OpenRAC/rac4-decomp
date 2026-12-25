/* Not matching yet: SIZE ours 2332 / disc 2388 (tools/try_func.py func_L01_00485140 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf6 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    vu0_q v[4];
    s32 color[4];
    f32 uv[4][2];
    u64 f70;
    u64 texture;
    u64 f80;
    u64 alpha;
} Quad;

typedef struct {
    u8 pad0[0x1C];
    f32 radius;
    f32 phase;
    u8 pad24[0x2C - 0x24];
    s32 second;
} Ring;

typedef struct {
    vu0_q f0;
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Ring *ring;
    u8 padB0[0xB8 - 0xB0];
    u8 *frame;
} Moby;

f32 D_00221B18 = 40.0f;
s32 D_00221B1C = 0x806080a0;
s32 D_00221B20 = 0x406080;
s32 D_00221B24 = 0x40A04020;
s32 D_00221B28 = 0x802010;
s32 D_00221B2C = 0x17;
s32 D_00221B30 = 2;
s32 D_00221B34 = 1;
f32 D_00221B38 = 2.0f;
extern s32 D_00222B10[2];
extern f32 D_003A9CE8[4][2];
extern u64 func_00448F98(s32, s32);
extern void func_0044DB58(void *, Quad *, vu0_q *, s32);
extern f32 func_00453B10(f32, f32);
extern s32 func_00453C68(s32, s32, f32);
extern f32 func_00472630(f32, f32);
extern void func_L01_0055B1C0(Quad *, s32, s32, s32);

/* A row (x, y, z, 0). */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z)
{
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Sine and cosine of the three angles. */
#define GET_PAIRS(angles, qx, qy, qz, vf15)    \
    qx = vu0_call_c60(angles[0], vf15);        \
    qy = vu0_call_c60(angles[1], vf15);        \
    qz = vu0_call_c60(angles[2], vf15)

/* Three angles to a matrix. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle)
{
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q qx, qy, qz;

    vu0_store_unit(&m[3]);
    GET_PAIRS(angle, qx, qy, qz, vf15);
    sc[0] = vec_x(qx);
    sc[1] = vec_x(__builtin_prot3w(qx));
    sx = sc[0];
    cx = sc[1];
    sc[0] = vec_x(qy);
    sc[1] = vec_x(__builtin_prot3w(qy));
    sy = sc[0];
    cy = sc[1];
    sc[0] = vec_x(qz);
    sc[1] = vec_x(__builtin_prot3w(qz));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* The unit matrix. */
static __inline__ void unit_matrix(vu0_q *m)
{
    m[3] = vu0_copy(vu0_unit_r());
    m[2] = vu0_rotate_lanes(m[3]);
    m[1] = vu0_rotate_lanes(m[2]);
    m[0] = vu0_rotate_lanes(m[1]);
}

/* The level vector of a length from the sine and the cosine of its angle. */
static __inline__ vu0_q level_vector(vu0_q lanes, f32 length)
{
    f32 pair[2];
    f32 x, y;

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    y = pair[0] * length;
    x = pair[1] * length;
    return vu0_join(vu0_quad_floats(x, y), vu0_pair_const_q(0, 0));
}

/* Turns the matrix m by the matrix step. */
static __inline__ void turn_matrix(vu0_q *m, const vu0_q *step)
{
    vu0_q x = m[0];
    vu0_q y = m[1];
    vu0_q z = m[2];
    s32 acc;

    m[0] = vu0_turn_row(step[0], x, y, z, acc);
    m[1] = vu0_turn_row(step[1], x, y, z, acc);
    m[2] = vu0_turn_row(step[2], x, y, z, acc);
}

/* Moves a point to a height. */
static __inline__ void set_height(vu0_q *point, f32 z)
{
    *point = vu0_set_z(*point, vu0_float_x(z));
}

/* Puts a corner at a height. */
static __inline__ void put_corner(Quad *quad, s32 n, vu0_q point, f32 z)
{
    quad->v[n] = point;
    set_height(&quad->v[n], z);
}

/* Draws a ring that spreads from the moby, as 24 segments of three nested bands each: once in its two colors, which fade
   with its size, and once more in plain grey. */
void func_L01_00485140(Moby *moby)
{
    Quad quads[3];
    vu0_q matrix[4];
    vu0_q step[4];
    vu0_q unit[4];
    f32 angles[4];
    Ring *ring;
    f32 fade, phase;
    s32 i, j, n;
    s32 vf15;

    {
        s32 m, k;

        for (m = 2; m != -1; m--) {
            for (k = 3; k != -1; k--) {
            }
        }
    }
    ring = moby->ring;
    unit_matrix(unit);
    angles[0] = 0.0f;
    angles[1] = 0.0f;
    angles[2] = 0.2617994f;
    angles[3] = 0.0f;
    matrix[0] = ((vu0_q *)(moby->frame + 0xC0))[0];
    matrix[1] = ((vu0_q *)(moby->frame + 0xC0))[1];
    matrix[2] = ((vu0_q *)(moby->frame + 0xC0))[2];
    matrix[3] = moby->position;
    euler_basis(step, angles);
    fade = (D_00221B18 - ring->radius) * 0.5f;
    phase = ring->phase - (s32)ring->phase;
    fade = fade > 1.0f ? 1.0f : fade;
    fade = fade < 0.0f ? 0.0f : fade;
    for (i = 0; i < 3; i++) {
        vu0_q start, end;
        f32 angle, next, radius, height;
        s32 color;

        quads[i].texture = func_00448F98(D_00221B2C, 1);
        quads[i].f80 = 0xFF9000000260;
        quads[i].f70 = 5;
        quads[i].alpha = ((u64)D_00221B30 << 2) | ((u64)D_00221B34 << 6) | ((u64)0x8000 << 24);
        radius = ring->radius - i * 0.05f;
        angle = i * 0.08726646f;
        next = func_00453B10(angle, 0.2617994f);
        start = vu0_set_xyz(start, level_vector(vu0_call_c60(angle, vf15), radius));
        start = vu0_set_w(start, vu0_w_const(0x3F80));
        end = vu0_set_xyz(end, level_vector(vu0_call_c60(next, vf15), radius));
        end = vu0_set_w(end, vu0_w_const(0x3F80));
        height = phase * (D_00221B38 + func_00472630(0.2f, 0.6f));
        put_corner(&quads[i], 0, start, height);
        put_corner(&quads[i], 1, start, -height);
        put_corner(&quads[i], 2, end, height);
        put_corner(&quads[i], 3, end, -height);
        if (ring->second) {
            color = func_00453C68(D_00221B28, D_00221B24, (1.0f - phase) * fade);
        } else {
            color = func_00453C68(D_00221B20, D_00221B1C, (1.0f - phase) * fade);
        }
        for (j = 0; j < 4; j++) {
            quads[i].color[j] = color;
            quads[i].uv[j][0] = D_003A9CE8[j][0];
            quads[i].uv[j][1] = D_003A9CE8[j][1];
        }
        phase = phase >= 0.666f ? phase + -0.666f : phase + 0.333f;
    }
    for (n = 0; n < 24; n++) {
        turn_matrix(matrix, step);
        func_0044DB58(D_00222B10, &quads[0], matrix, 1);
        func_0044DB58(D_00222B10, &quads[1], matrix, 1);
        func_0044DB58(D_00222B10, &quads[2], matrix, 1);
    }
    for (i = 0; i < 3; i++) {
        vu0_q start, end;
        f32 angle, next, radius, height;

        if (ring->second) {
            func_L01_0055B1C0(&quads[i], D_00221B2C, 1, 0x80);
        } else {
            func_L01_0055B1C0(&quads[i], D_00221B2C, 3, 0x80);
        }
        radius = ring->radius - i * 0.05f;
        angle = i * 0.08726646f;
        next = func_00453B10(angle, 0.2617994f);
        start = vu0_set_xyz(start, level_vector(vu0_call_c60(angle, vf15), radius));
        start = vu0_set_w(start, vu0_w_const(0x3F80));
        end = vu0_set_xyz(end, level_vector(vu0_call_c60(next, vf15), radius));
        end = vu0_set_w(end, vu0_w_const(0x3F80));
        height = phase * 0.75f;
        put_corner(&quads[i], 0, start, height);
        put_corner(&quads[i], 1, start, -height);
        put_corner(&quads[i], 2, end, height);
        put_corner(&quads[i], 3, end, -height);
        for (j = 0; j < 4; j++) {
            quads[i].color[j] = 0x3F7F7F7F;
            quads[i].uv[j][0] = D_003A9CE8[j][0];
            quads[i].uv[j][1] = D_003A9CE8[j][1];
        }
        phase = phase >= 0.666f ? phase + -0.666f : phase + 0.333f;
    }
    for (n = 0; n < 24; n++) {
        turn_matrix(matrix, step);
        func_0044DB58(D_00222B10, &quads[0], matrix, 1);
        func_0044DB58(D_00222B10, &quads[1], matrix, 1);
        func_0044DB58(D_00222B10, &quads[2], matrix, 1);
    }
}
