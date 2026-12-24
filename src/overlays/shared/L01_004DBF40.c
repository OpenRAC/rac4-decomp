/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    u32 f0;
    u32 f4;
} Colors;

typedef struct {
    u8 pad00[8];
    s32 f08;
    u8 pad0C[0x44];
    f32 f50;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x12];
    s16 f32_;
    u8 pad34[0x78];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern vu0_q *D_00222B10;
extern u32 *D_00222B14;
extern TexCoord *D_00222B18;
extern s32 D_00222B28[2];
extern vu0_q D_002301C0[];
extern s32 D_0021DDB8;
extern s32 D_0021E824;
extern Colors D_003BDC08[];
extern f32 D_003AC9C0[];
extern f32 D_003ACAC8[];

extern s32 func_00452D98(void *, vu0_q *, f32, f32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D938(void *, s32, s32, s32);

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q v = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Draws three rings that rise from a moby and fade, in its own colour, each a third of the way behind the last. */
void func_L01_004DBF40(Moby *moby) {
    Vars *vars;
    f32 range, alpha, phase;
    s32 count, step, i, j, verts;
    u32 color;

    if (func_00452D98(D_00222B28, &moby->position, moby->f32_, 4.0f) == -1) {
        return;
    }
    vars = moby->vars;
    range = distance(moby->position, D_002301C0[0]);
    if (range > 40.0f) {
        return;
    }
    count = 16;
    if (range > 24.0f) {
        count = 8;
    }
    step = 64 / count;
    alpha = 1.0f;
    if (range > 32.0f) {
        alpha = 1.0f - (range - 32.0f) * 0.125f;
    }
    alpha *= vars->f50 * 128.0f;
    if (D_0021E824 == 1) {
        color = D_003BDC08[vars->f08].f0 & 0xFFFFFF;
    } else {
        color = D_003BDC08[0].f0 & 0xFFFFFF;
    }
    func_0044D538(&D_00222B10, 0x20);
    func_0044D2B8(&D_00222B10, 0, 1, 1);
    phase = (f32)(D_0021DDB8 % 40) / 40.0f;
    verts = (count + 1) * 2;
    for (i = 0; i < 3; i++) {
        f32 fade = 1.0f - fabs_asm(0.5f - phase) * 2.0f;
        vu0_q *points = D_00222B10;
        u32 *colors = D_00222B14;
        TexCoord *coords = D_00222B18;
        f32 middle = i * 0.2f;
        u32 color0 = color | ((s32)(alpha * fade) << 24);
        u32 color1 = color | ((s32)(alpha * 0.5f * fade) << 24);

        for (j = 0; j <= count; j++) {
            f32 y = D_003ACAC8[j * step];
            f32 x = D_003AC9C0[j * step];
            vu0_q way = vu0_turn(vu0_join(vu0_quad_floats(x, y), vu0_pair_const_q(0, 0)), moby->basis);

            points[0] = vu0_add_xyz(moby->position, vu0_scale_xyz(way, vu0_const_x(0x40400000)));
            points[0] = vu0_add_z(points[0], vu0_float_x(phase * 1.4f + 0.7f));
            points[1] = vu0_add_xyz(moby->position, vu0_scale_xyz(way, vu0_const_x(0x40800000)));
            points[1] = vu0_add_z(points[1], vu0_float_x(phase * 1.4f + 0.5f));
            colors[0] = color0;
            colors[1] = color1;
            coords[0].u = y * (0.8f - phase * 0.3f) + middle;
            coords[0].v = x * (0.8f - phase * 0.3f) + middle;
            coords[1].u = y * (1.0f - phase * 0.3f) + middle;
            coords[1].v = x * (1.0f - phase * 0.3f) + middle;
            points += 2;
            colors += 2;
            coords += 2;
        }
        func_0044D938(&D_00222B10, verts, 1, 1);
        phase += 1.0f / 3.0f;
        if (phase > 1.0f) {
            phase -= 1.0f;
        }
    }
}
