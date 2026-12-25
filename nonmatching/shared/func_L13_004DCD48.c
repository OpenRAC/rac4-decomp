/* Not matching yet: SIZE ours 1276 / disc 1284 (tools/try_func.py func_L13_004DCD48 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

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

extern s32 D_0021DDB8;
extern vu0_q *D_00222710;
extern u32 *D_00222714;
extern f32 *D_00222718;

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D938(void *, s32, s32, s32);

/* The sine and cosine of an angle as lanes. */
static __inline__ vu0_q sine_cosine(f32 angle, vu0_q *vf15) {
    return vu0_call_c60_vf(angle, *vf15);
}

/* The rotation matrix of three angles. */
static __inline__ void euler_rows(vu0_q *rows, const f32 *angle) {
    vu0_q xy, lanes;
    f32 sc[2];
    vu0_q vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = sine_cosine(angle[0], &vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = sine_cosine(angle[1], &vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = sine_cosine(angle[2], &vf15);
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

/* The rotation matrix of three angles. */
static __inline__ f32 part_of(s32 a, s32 b) { return (f32)a / (f32)b; }
static __inline__ f32 part_of2(s32 a, const s32 *b) { return (f32)(a % *b) / (f32)*b; }
/* Where a counter stands in a period, from 0 to 1. */
static __inline__ f32 phase_of(s32 count, s32 period) {
    return (f32)(count % period) / (f32)period;
}

static __inline__ void set4(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

/* Draws a tube of energy around an object in three passes: a dark one whose picture moves round it, a faint one that moves the
 * other way, and a last one without a picture of its own. */
void func_L13_004DCD48(Moby *moby) {
    f32 angles[4];
    vu0_q rows[3];
    vu0_q top, bottom, center, place, xy, zw;
    f32 start, turn, high;
    s32 i;
    s32 period = 180;
    f32 step, tall;

    period = 180; start = (f32)(D_0021DDB8 % period) / (f32)period;
    tall = 4.0f;step = 0.041666668f;xy = vu0_pair_const_q(0x402CCCCD, 0);top = vu0_join(xy, vu0_pair_const_q(0, 0x3F800000));bottom = vu0_join(xy, vu0_load_pair(moby->vars->height, 0));
    place = moby->position;
    set4(angles, 0, 0, 0.2617994f, 0);
    
    euler_rows(rows, angles);
    turn = start; high = start + tall;
    D_00222710[0] = vu0_add_xyz(top, place);
    D_00222714[0] = 0x30000000;
    D_00222718[0] = turn;
    D_00222718[1] = 0.0f;
    D_00222710[1] = vu0_add_xyz(bottom, place);
    D_00222714[1] = 0x30000000;
    D_00222718[2] = turn;
    D_00222718[3] = tall;
    center = place;
    for (i = 2; i < 50; i += 2) {
        top = vu0_turn_xyz(top, rows);
        bottom = vu0_turn_xyz(bottom, rows);
        turn += step;
        D_00222710[i] = vu0_add_xyz(top, center);
        D_00222714[i] = 0x30000000;
        D_00222718[i * 2] = turn;
        D_00222718[i * 2 + 1] = 0.0f;
        D_00222710[i + 1] = vu0_add_xyz(bottom, center);
        D_00222714[i + 1] = 0x30000000;
        D_00222718[i * 2 + 2] = turn;
        D_00222718[i * 2 + 3] = high;
    }
    func_0044D2B8(&D_00222710, 2, 1, 1);
    func_0044D538(&D_00222710, 50);
    func_0044D938(&D_00222710, i, 1, 1);
    turn = -start;
    D_00222714[0] = 0x40101010;
    D_00222718[0] = turn;
    D_00222718[1] = tall;
    D_00222714[1] = 0x40101010;
    D_00222718[2] = turn;
    D_00222718[3] = 0.0f;
    for (i = 2; i < 50; i += 2) {
        turn += step;
        D_00222714[i] = 0x40101010;
        D_00222718[i * 2] = turn;
        D_00222718[i * 2 + 1] = tall;
        D_00222714[i + 1] = 0x40101010;
        D_00222718[i * 2 + 2] = turn;
        D_00222718[i * 2 + 3] = 0.0f;
    }
    func_0044D2B8(&D_00222710, 0, 1, 1);
    func_0044D938(&D_00222710, i, 1, 1);
    for (i = 0; i < 50; i++) {
        D_00222714[i] = 0x90000000;
    }
    func_0044D2B8(&D_00222710, 1, 1, 1);
    func_0044D938(&D_00222710, i, 1, 1);
}
