/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
/* PAL near miss. SIZE ours 2380 / disc 2388.
 * Check: python3 tools/check_func.py --version pal func_L01_00486738 nonmatching/pal/shared/func_L01_00486738.c --diff */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[4][2];
    u64 gs[4];
} Quad;

typedef struct {
    u8 pad00[0x1C];
    f32 radius;
    f32 phase;
    u8 pad24[8];
    s32 f2C;
} Vars;

typedef struct {
    u8 pad00[0xC0];
    vu0_q basis[3];
} Joint;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xB8 - 0xB0];
    Joint *fB8;
} Moby;

f32 D_L01_00221BC8 = 40.0f;
s32 D_L01_00221BCC = 0x806080A0;
s32 D_L01_00221BD0 = 0x00406080;
s32 D_L01_00221BD4 = 0x40A04020;
s32 D_L01_00221BD8 = 0x00802010;
s32 D_L01_00221BDC = 23;
s32 D_L01_00221BE0 = 2;
s32 D_L01_00221BE4 = 1;
f32 D_L01_00221BE8 = 2.0f;

extern f32 D_L01_003A9CE8[4][2];
extern vu0_q *D_L00_00222350;
extern u64 func_004495D8(s32, s32);
extern f32 func_00454328(f32, f32);
extern s32 func_00454480(s32, s32, f32);
extern f32 func_00472F10(f32, f32);
extern void func_0044E200(void *, Quad *, vu0_q *, s32);
extern void func_L01_0055DDB0(Quad *, s32, s32, s32);

static __inline__ void init_corners(void) {
    s32 k;

    for (k = 3; k != -1; k--) {
    }
}

static __inline__ void init_quads(void) {
    s32 i;

    for (i = 2; i != -1; i--) {
        init_corners();
    }
}

static __inline__ vu0_q unit_w(void) {
    vu0_q v;
    __asm__("vmove.xyzw %0, $vf0" : "=j"(v));
    return v;
}

static __inline__ void unit_rows(vu0_q *m) {
    vu0_q w = unit_w();
    vu0_q z = vu0_rotate_lanes(w);
    vu0_q y = vu0_rotate_lanes(z);

    m[3] = w;
    m[0] = vu0_rotate_lanes(y);
    m[2] = z;
    m[1] = y;
}

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The sine and the cosine of an angle. */
static __inline__ void sin_cos(f32 angle, f32 *sine, f32 *cosine) {
    f32 pair[2];
    vu0_q vf15;
    vu0_q lanes = vu0_call_c60_vf(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    *sine = pair[0];
    *cosine = pair[1];
}

static __inline__ void split(vu0_q lanes, f32 *sine, f32 *cosine) {
    f32 pair[2];

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    *sine = pair[0];
    *cosine = pair[1];
}

/* The three rows of a turn about x, y and z. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q x, y, z;
    s32 vf15;

    x = vu0_call_c60(angle[0], vf15), split(x, &sx, &cx), y = vu0_call_c60(angle[1], vf15), split(y, &sy, &cy), z = vu0_call_c60(angle[2], vf15), split(z, &sz, &cz);
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
    m[3] = vu0_unit_r();
}

static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

/* Turns a matrix by another one. */
static __inline__ void multiply(vu0_q *out, const vu0_q *a, const vu0_q *m) {
    s32 acc;
    vu0_q x = m[0], y = m[1], z = m[2];
    vu0_q p = a[0], q = a[1], r = a[2];

    out[0] = vu0_turn_row(p, x, y, z, acc);
    out[1] = vu0_turn_row(q, x, y, z, acc);
    out[2] = vu0_turn_row(r, x, y, z, acc);
}

/* A point at an angle and a distance. */
static __inline__ vu0_q around(vu0_q v, f32 x, f32 y, f32 length) {
    v = vu0_set_xyz(v, vu0_join(vu0_quad_floats(y * length, x * length), vu0_pair_const_q(0, 0)));
    return vu0_set_w(v, vu0_w_bits(0x3F800000));
}

/* The four corners of one piece: two points, each above and below. */
static __inline__ void raise_corners(vu0_q *v, vu0_q left, vu0_q right, f32 height) {
    v[0] = left;
    v[0] = vu0_set_z(v[0], vu0_float_x(height));
    v[1] = left;
    v[1] = vu0_set_z(v[1], vu0_float_x(-height));
    v[2] = right;
    v[2] = vu0_set_z(v[2], vu0_float_x(height));
    v[3] = right;
    v[3] = vu0_set_z(v[3], vu0_float_x(-height));
}

static __inline__ void set_height(vu0_q *v, f32 height) {
    *v = vu0_set_z(*v, vu0_float_x(height));
}

static __inline__ void set_corners(vu0_q *v, vu0_q left, vu0_q right, f32 height) {
    v[0] = left;
    set_height(&v[0], height);
    v[1] = left;
    set_height(&v[1], -height);
    v[2] = right;
    set_height(&v[2], height);
    v[3] = right;
    set_height(&v[3], -height);
}

static __inline__ vu0_q *corner(vu0_q *v, s32 k) {
    return &v[k];
}

/* The next piece is a third of the way further. */
static __inline__ f32 next_phase(f32 phase) {
    return phase + (phase >= 0.666f ? -0.666f : 0.333f);
}

/* Draws the two rings around an object: the rising waves and the ring itself. */
void func_L01_00486738(Moby *moby) {
    Quad quad[3];
    vu0_q m[4], turn[4], unit[4];
    f32 angle[4];
    Vars *vars = moby->vars;
    f32 step = 0.2617994f;
    f32 phase, fade;
    s32 i, j, k, n, c, o;

    init_quads();
    angle[0] = 0.0f;
    angle[1] = 0.0f;
    angle[2] = step;
    angle[3] = 0.0f;
    unit_rows(unit);
    copy_rows(m, moby->fB8->basis);
    m[3] = moby->position;
    euler_basis(turn, angle);
    phase = vars->phase - (f32)(s32)vars->phase;
    fade = (D_L01_00221BC8 - vars->radius) * 0.5f;
    fade = fade < 1.0f ? fade : 1.0f;
    fade = fade > 0.0f ? fade : 0.0f;
    for (i = 0; i < 3; i++) {
        vu0_q left, right, lanes, lanes2;
        s32 vf15;
        f32 x, y, side, next, radius, height;
        u32 color;

        quad[i].gs[1] = func_004495D8(D_L01_00221BDC, 1);
        quad[i].gs[2] = 0xFF9000000260;
        quad[i].gs[0] = 5;
        quad[i].gs[3] = ((s64)D_L01_00221BE0 << 2) | ((s64)D_L01_00221BE4 << 6) | 0x8000000000;
        radius = vars->radius - i * 0.05f;
        side = i * 0.08726646f;
        next = func_00454328(side, 0.2617994f);
        lanes = vu0_call_c60(side, vf15);
        split(lanes, &x, &y);
        left = around(left, x, y, radius);
        lanes2 = vu0_call_c60(next, vf15);
        split(lanes2, &x, &y);
        right = around(right, x, y, radius);
        height = phase * (D_L01_00221BE8 + func_00472F10(0.2f, 0.6f));
        *corner(quad[i].v, 0) = left; set_height(&quad[i].v[0], height);
        *corner(quad[i].v, 1) = left; set_height(&quad[i].v[1], -height);
        *corner(quad[i].v, 2) = right; set_height(&quad[i].v[2], height);
        *corner(quad[i].v, 3) = right; set_height(&quad[i].v[3], -height);
        if (vars->f2C) {
            color = func_00454480(D_L01_00221BD8, D_L01_00221BD4, (1.0f - phase) * fade);
        } else {
            color = func_00454480(D_L01_00221BD0, D_L01_00221BCC, (1.0f - phase) * fade);
        }
        for (k = 0; k < 4; k++) {
            quad[i].color[k] = color;
            quad[i].uv[k][0] = D_L01_003A9CE8[k][0];
            quad[i].uv[k][1] = D_L01_003A9CE8[k][1];
        }
        phase = next_phase(phase);
    }
    for (n = 0; n < 24; n++) {
        multiply(m, turn, m);
        func_0044E200(&D_L00_00222350, &quad[0], m, 1);
        func_0044E200(&D_L00_00222350, &quad[1], m, 1);
        func_0044E200(&D_L00_00222350, &quad[2], m, 1);
    }
    for (j = 0; j < 3; j++) {
        vu0_q left, right, lanes, lanes2;
        s32 vf15;
        f32 x, y, side, next, radius, height;

        if (vars->f2C) {
            func_L01_0055DDB0(&quad[j], D_L01_00221BDC, 1, 0x80);
        } else {
            func_L01_0055DDB0(&quad[j], D_L01_00221BDC, 3, 0x80);
        }
        radius = vars->radius - j * 0.05f;
        side = j * 0.08726646f;
        next = func_00454328(side, 0.2617994f);
        lanes = vu0_call_c60(side, vf15);
        split(lanes, &x, &y);
        left = around(left, x, y, radius);
        lanes2 = vu0_call_c60(next, vf15);
        split(lanes2, &x, &y);
        right = around(right, x, y, radius);
        height = phase * 0.75f;
        *corner(quad[j].v, 0) = left; set_height(&quad[j].v[0], height);
        *corner(quad[j].v, 1) = left; set_height(&quad[j].v[1], -height);
        *corner(quad[j].v, 2) = right; set_height(&quad[j].v[2], height);
        *corner(quad[j].v, 3) = right; set_height(&quad[j].v[3], -height);
        for (c = 0; c < 4; c++) {
            quad[j].color[c] = 0x3F7F7F7F;
            quad[j].uv[c][0] = D_L01_003A9CE8[c][0];
            quad[j].uv[c][1] = D_L01_003A9CE8[c][1];
        }
        phase = next_phase(phase);
    }
    for (o = 0; o < 24; o++) {
        multiply(m, turn, m);
        func_0044E200(&D_L00_00222350, &quad[0], m, 1);
        func_0044E200(&D_L00_00222350, &quad[1], m, 1);
        func_0044E200(&D_L00_00222350, &quad[2], m, 1);
    }
}
