/* cflags: @divpad -G16 -ffast-math -mvu0-use-vf0-vf11 -fno-rerun-loop-opt */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

/* What drives the ship: a strength for all of it, and two side flames with a strength and two angles each. */
typedef struct {
    u8 pad000[0x26E];
    u8 strength;
    u8 pad26F[0x282 - 0x26F];
    u8 side_strength[2];
    f32 pitch[2];
    f32 roll[2];
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q rows[3];
} Moby;

typedef struct {
    s32 color;
    u8 pad04[0x28];
} Ring;

extern vu0_q D_L01_002226C0;
extern vu0_q D_L01_00222700;
f32 D_L01_00222698[3] = {1.25f, 1.5f, 2.0f};
f32 D_L01_002226A8[3] = {1.25f, 1.6f, 2.2f};
vu0_q *D_L01_002226D0 = &D_L01_002226C0;
f32 D_L01_002226D4 = 0.17f;
f32 D_L01_002226D8[3] = {1.25f, 1.5f, 2.0f};
f32 D_L01_002226E8[3] = {1.25f, 1.75f, 2.4f};
vu0_q *D_L01_00222710 = &D_L01_00222700;
f32 D_L01_00222714 = 0.62f;
extern s32 D_0021DE40;
extern s32 D_00221388;
extern Ring D_L01_003ABD28[6];
extern Ring D_L01_003ABE30[6];

extern void func_L00_00698EB8(vu0_q *, f32);
extern f32 func_00454410(f32, f32);
extern f32 func_00454328(f32, f32);
extern s32 func_00454480(s32, s32, f32);
extern void func_004500F8(void *, vu0_q *, s32, f32, u32, s32, s32, f32, f32);
extern f32 func_00472EB8(f32, f32);
extern void func_L01_00558158(void *, vu0_q *, Ring *, s32, f32, f32, s32, s32, s32, s32);

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The rows of a turn about x, y and z. */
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
    m[3] = vu0_unit_r();
}

/* Turns three rows by three others. */
static __inline__ void turn_rows(vu0_q *out, const vu0_q *in, const vu0_q *by) {
    vu0_q x = by[0], y = by[1], z = by[2];
    s32 acc;

    out[0] = vu0_turn_row(in[0], x, y, z, acc);
    out[1] = vu0_turn_row(in[1], x, y, z, acc);
    out[2] = vu0_turn_row(in[2], x, y, z, acc);
}

/* The matrix of a side flame: the nozzle's rows in the flame's order, with their lengths, at the nozzle. */
static __inline__ void flame_base(vu0_q *out, const vu0_q *m, const f32 *x, const f32 *y, const f32 *z, const vu0_q *nozzle, Moby *moby) {
    out[0] = vu0_scale_xyz(m[2], vu0_load_x(*x));
    out[1] = vu0_scale_xyz(m[1], vu0_load_x(*y));
    out[2] = vu0_scale_xyz(m[0], vu0_load_x(*z));
    out[3] = vu0_turn_point(*nozzle, moby->rows, moby->position);
}

/* The matrix of the rings at a nozzle. */
static __inline__ void ring_base(vu0_q *out, const vu0_q *m, const f32 *x, const f32 *y, const f32 *z, const vu0_q *nozzle, Moby *moby) {
    out[0] = vu0_scale_xyz(m[0], vu0_load_x(*z));
    out[1] = vu0_scale_xyz(m[1], vu0_load_x(*y));
    out[2] = vu0_scale_xyz(m[2], vu0_load_x(*x));
    out[3] = vu0_turn_point(*nozzle, moby->rows, moby->position);
}

/* A side flame's own turn in front of its nozzle's matrix. */
static __inline__ void flame_matrix(vu0_q *out, const f32 *angle, const vu0_q *base) {
    vu0_q x, y, z, w;
    s32 acc;

    euler_basis(out, angle);
    x = base[0];
    y = base[1];
    z = base[2];
    w = base[3];
    out[0] = vu0_turn4_row(out[0], x, y, z, w, acc);
    out[1] = vu0_turn4_row(out[1], x, y, z, w, acc);
    out[2] = vu0_turn4_row(out[2], x, y, z, w, acc);
    out[3] = vu0_turn4_row(out[3], x, y, z, w, acc);
}

/* How far two turns are apart. */
static __inline__ f32 turn_between(f32 from, f32 to) {
    return func_00454410(from, to);
}

/* One number divided by another. */
static __inline__ f32 over(f32 a, f32 b) {
    return a / b;
}

/* Where a flame's texture stands: it runs round in twenty frames, each flame a fifth further. */
static __inline__ f32 phase_of(s32 time, s32 i) {
    f32 period = 17.0f;

    return (time % 17) / period + (f32)i * 0.2f;
}

/* Draws the ship's two side flames while they are on, and the rings of its two nozzles, which glow with its strength. */
void func_L01_004FFEC0(Moby *moby) {
    f32 angle[4];
    vu0_q spin[3];
    vu0_q first[3];
    vu0_q second[3];
    vu0_q first_base[4];
    vu0_q second_base[4];
    vu0_q out[4];
    Vars *vars = moby->vars;
    f32 glow, round;
    s32 color;
    s32 i;

    if (vars == 0)
        return;
    func_L00_00698EB8(spin, D_L01_002226D4);
    turn_rows(first, spin, moby->rows);
    func_L00_00698EB8(spin, D_L01_00222714);
    turn_rows(second, spin, moby->rows);
    if (vars->strength != 0) {
        s32 has_first = 0;
        s32 has_second = 0;

        for (i = 0; i < 2; i++) {
            if (vars->side_strength[i] != 0) {
                f32 fade = over(vars->side_strength[i], 50.0f);
                s32 color;

                if (turn_between(0.0f, vars->roll[i]) < 1.5707964f) {
                    if (!has_first) {
                        flame_base(first_base, first, &D_L01_002226A8[0], &D_L01_002226A8[1], &D_L01_002226A8[2], D_L01_002226D0, moby);
                        has_first = 1;
                    }
                    angle[0] = vars->roll[i];
                    angle[1] = func_00454328(vars->pitch[i], D_L01_002226D4);
                    angle[2] = 0.0f;
                    flame_matrix(out, angle, first_base);
                } else {
                    if (!has_second) {
                        flame_base(second_base, second, &D_L01_002226E8[0], &D_L01_002226E8[1], &D_L01_002226E8[2], D_L01_00222710, moby);
                        has_second = 1;
                    }
                    angle[0] = vars->roll[i];
                    angle[1] = func_00454328(vars->pitch[i], D_L01_00222714);
                    angle[2] = 0.0f;
                    flame_matrix(out, angle, second_base);
                }
                color = func_00454480(0x80000000, 0xFFFFFFFF, fade);
                func_004500F8(&D_00221388, out, 0x42, phase_of(D_0021DE40, i), color, 5, 0, 0.3f, 1.5f);
            }
        }
    }
    if (vars->strength >= 26) {
        f32 full = 25.0f;

        glow = (vars->strength - 25) / full;
    } else {
        glow = 0.0f;
    }
    glow += func_00472EB8(0.0f, 0.1f);
    glow = glow > 1.0f ? 1.0f : glow;
    color = func_00454480(0x80806040, 0xFF806040, glow);
    for (i = 0; i < 5; i++)
        D_L01_003ABD28[i].color = color;
    D_L01_003ABD28[5].color = color & 0xFF000000;
    ring_base(first_base, first, &D_L01_00222698[0], &D_L01_00222698[1], &D_L01_00222698[2], D_L01_002226D0, moby);
    round = 33.0f;
    glow = (D_0021DE40 % 33) / round;
    func_L01_00558158(&D_00221388, first_base, D_L01_003ABD28, 6, 0.0f, glow, 0x20, 0, 0x10, 1);
    for (i = 0; i < 5; i++)
        D_L01_003ABE30[i].color = color;
    D_L01_003ABE30[5].color = color & 0xFF000000;
    ring_base(second_base, second, &D_L01_002226D8[0], &D_L01_002226D8[1], &D_L01_002226D8[2], D_L01_00222710, moby);
    func_L01_00558158(&D_00221388, second_base, D_L01_003ABE30, 6, 0.0f, -glow, 0x20, 0, 0x10, 1);
}
