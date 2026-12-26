/* cflags: -mvu0-use-vf0-vf6 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q v[4];
    s32 color[4];
    f32 uv[4][2];
    u64 clamp;
    u64 texture;
    u64 f80;
    u64 alpha;
} RingQuad;

typedef struct {
    u8 pad0[0x1C];
    f32 radius;
    f32 phase;
    u8 pad24[0x2C - 0x24];
    s32 second;
} Ring;

typedef struct {
    vu0_q bounding_sphere;
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Ring *ring;
    u8 padB0[0xB8 - 0xB0];
    u8 *frame;
} Moby;

f32 damage_ring_fade_radius = 40.0f;
s32 damage_ring_color = 0x806080a0;
s32 damage_ring_faded_color = 0x406080;
s32 damage_ring_second_color = 0x40A04020;
s32 damage_ring_second_faded_color = 0x802010;
s32 damage_ring_texture = 0x17;
s32 damage_ring_blend_b = 2;
s32 damage_ring_blend_d = 1;
f32 damage_ring_band_height = 2.0f;
extern s32 quad_corners[2];
extern f32 damage_ring_quad_uvs[4][2];
extern u64 texture_cache_get_tex0(s32, s32);
extern void gfx_draw_textured_quad(void *, RingQuad *, vu0_q *, s32);
extern f32 angle_add_pal(f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern void quad_set_texture_state(RingQuad *, s32, s32, s32);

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

/* The level vector of a length from the sine and the cosine of its angle. */
static __inline__ vu0_q level_vector(vu0_q lanes, f32 length)
{
    f32 pair[2];
    f32 x, y;

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    x = pair[1] * length;
    y = pair[0] * length;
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
static __inline__ void put_corner(RingQuad *quad, s32 n, vu0_q point, f32 z)
{
    quad->v[n] = point;
    set_height(&quad->v[n], z);
}

/* Stores a corner of a quad. */
static __inline__ void put_c(RingQuad *quad, s32 n, vu0_q point)
{
    quad->v[n] = point;
}

/* Three rows of a matrix. */
static __inline__ void copy_axes(vu0_q *to, const vu0_q *from)
{
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}

/* The same vector. */
static __inline__ vu0_q settled(vu0_q v)
{
    /* FAKEMATCH: no code. The disc's first scheduling pass has one more step between the first point's vector and the
       vmove.xyz that reads it (seen in mult's $a0 and the corners' $v1, $t0, $a1); GCC folds a plain copy written there. */
    __asm__("" : "+r"(v));
    return v;
}

/* The same number. */
static __inline__ f32 settled_f(f32 x)
{
    /* FAKEMATCH: no code. The addresses of the colors and uvs get $s4..$s6 by 10 * 10000 / life in whole numbers: at a life
       of 404, 403 and 402 insns two of them tie and exchange registers, at 405, 404 and 403 they do not. */
    __asm__("" : "+f"(x));
    return x;
}

/* Draws a ring that spreads from the moby, as 24 segments of three nested bands each: once in its two colors, which fade
   with its size, and once more in plain grey. start and end are read before they are set, as on the disc (lqc2 from 0x290,
   0x2A0, 0x2B0 and 0x2C0($sp)): the two moves then replace all four lanes. */
void damage_ring_draw(Moby *moby)
{
    RingQuad quads[3];
    vu0_q matrix[4];
    vu0_q step[4];
    vu0_q unit[4];
    f32 angles[4];
    Ring *ring;
    f32 fade, phase, turn;
    s32 flag;
    vu0_q w, row;
    s32 m, k;
    s32 vf15;

    m = 2;
    w = vu0_copy(vu0_unit_r());
    turn = 0.2617994f;
    flag = 0;
    for (; m != -1; m--) {
        for (k = 3; k != -1; k--) {
        }
    }
    ring = moby->ring;
    row = w;
    unit[2] = vu0_rotate_lanes(row);
    unit[1] = vu0_rotate_lanes(unit[2]);
    unit[0] = vu0_rotate_lanes(unit[1]);
    angles[0] = 0.0f;
    angles[1] = 0.0f;
    angles[2] = turn;
    angles[3] = 0.0f;
    /* FAKEMATCH: never true, and gcse removes it. It ends cse1's block between the store of turn and its read in euler_basis:
       otherwise the mfc1 reads turn itself, and gcse moves it in front of the empty loops. */
    if (flag) {
        angles[0] = turn;
    }
    unit[3] = row;
    copy_axes(matrix, (vu0_q *)(moby->frame + 0xC0));
    matrix[3] = moby->position;
    euler_basis(step, angles);
    fade = settled_f((damage_ring_fade_radius - ring->radius) * 0.5f);
    phase = ring->phase - (s32)ring->phase;
    fade = fade > 1.0f ? 1.0f : fade;
    fade = fade < 0.0f ? 0.0f : fade;
    {
        s32 i;

        for (i = 0; i < 3; i++) {
            vu0_q start, end;
            f32 angle, next, radius, height;
            s32 color;

            quads[i].texture = texture_cache_get_tex0(damage_ring_texture, 1);
            quads[i].f80 = 0xFF9000000260;
            quads[i].clamp = 5;
            quads[i].alpha = ((u64)damage_ring_blend_b << 2) | ((u64)damage_ring_blend_d << 6) | ((u64)0x8000 << 24);
            radius = ring->radius - i * 0.05f;
            angle = i * 0.08726646f;
            next = angle_add_pal(angle, 0.2617994f);
            start = vu0_set_xyz(start, level_vector(vu0_call_c60(angle, vf15), radius));
            start = vu0_set_w(start, vu0_w_const(0x3F80));
            end = vu0_set_xyz(end, level_vector(vu0_call_c60(next, vf15), radius));
            end = vu0_set_w(end, vu0_w_const(0x3F80));
            height = phase * (damage_ring_band_height + rand_range_signed_pal(0.2f, 0.6f));
            put_corner(&quads[i], 0, start, height);
            put_corner(&quads[i], 1, start, -height);
            put_corner(&quads[i], 2, end, height);
            put_corner(&quads[i], 3, end, -height);
            if (ring->second) {
                color = color_mix_pal(damage_ring_second_faded_color, damage_ring_second_color, (1.0f - phase) * fade);
            } else {
                color = color_mix_pal(damage_ring_faded_color, damage_ring_color, (1.0f - phase) * fade);
            }
            {
                s32 j;

                for (j = 0; j < 4; j++) {
                    quads[i].color[j] = color;
                    quads[i].uv[j][0] = damage_ring_quad_uvs[j][0];
                    quads[i].uv[j][1] = damage_ring_quad_uvs[j][1];
                }
            }
            phase = phase >= 0.666f ? phase + -0.666f : phase + 0.333f;
        }
    }
    {
        s32 n;

        for (n = 0; n < 24; n++) {
            turn_matrix(matrix, step);
            gfx_draw_textured_quad(quad_corners, &quads[0], matrix, 1);
            gfx_draw_textured_quad(quad_corners, &quads[1], matrix, 1);
            gfx_draw_textured_quad(quad_corners, &quads[2], matrix, 1);
        }
    }
    {
        s32 i;

        for (i = 0; i < 3; i++) {
            vu0_q near, far, one;
            vu0_q start, end;
            f32 angle, next, radius, height;

            if (ring->second) {
                quad_set_texture_state(&quads[i], damage_ring_texture, 1, 0x80);
            } else {
                quad_set_texture_state(&quads[i], damage_ring_texture, 3, 0x80);
            }
            radius = ring->radius - i * 0.05f;
            angle = i * 0.08726646f;
            next = angle_add_pal(angle, 0.2617994f);
            one = vu0_w_const_int(0x3F80);
            near = vu0_call_c60(angle, vf15);
            far = vu0_call_c60(next, vf15);
            start = vu0_set_xyz(start, settled(level_vector(near, radius)));
            start = vu0_set_w(start, one);
            end = vu0_set_xyz(end, level_vector(far, radius));
            end = vu0_set_w(end, one);
            height = phase * 0.75f;
            put_c(&quads[i], 0, start);
            set_height(&quads[i].v[0], height);
            put_c(&quads[i], 1, start);
            set_height(&quads[i].v[1], -height);
            put_c(&quads[i], 2, end);
            set_height(&quads[i].v[2], height);
            put_c(&quads[i], 3, end);
            set_height(&quads[i].v[3], -height);
            {
                s32 j;

                for (j = 0; j < 4; j++) {
                    quads[i].color[j] = 0x3F7F7F7F;
                    quads[i].uv[j][0] = damage_ring_quad_uvs[j][0];
                    quads[i].uv[j][1] = damage_ring_quad_uvs[j][1];
                }
            }
            phase = phase >= 0.666f ? phase + -0.666f : phase + 0.333f;
        }
    }
    {
        s32 n;

        for (n = 0; n < 24; n++) {
            turn_matrix(matrix, step);
            gfx_draw_textured_quad(quad_corners, &quads[0], matrix, 1);
            gfx_draw_textured_quad(quad_corners, &quads[1], matrix, 1);
            gfx_draw_textured_quad(quad_corners, &quads[2], matrix, 1);
        }
    }
}
