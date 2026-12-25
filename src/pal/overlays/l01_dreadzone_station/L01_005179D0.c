/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x12];
    s16 f32_;
    u8 pad34[0x78];
    void *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern vu0_q *D_00222C10;
extern u32 *D_00222C14;
extern TexCoord *D_00222C18;
extern s32 D_00222C28[2];
extern vu0_q D_002302C0[];
extern s32 D_0021DE40;
typedef struct {
    u8 pad00[0x2EC];
    Moby *moby;
} Player;

extern Player *D_003660F8[];
extern f32 D_003AC9C0[];
extern f32 D_003ACAC8[];

s32 D_00222874 = 0x64;
f32 D_00222870 = 1.0f;
f32 D_0022286C = 128.0f;

extern s32 func_004535C0(void *, vu0_q *, f32, f32);
extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044DBE0(void *, s32);
extern void func_0044DFE0(void *, s32, s32, s32);

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q v = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Draws three rings that rise from a moby and fade, each a third of the way behind the last. While the first player
   stands on it they are lower and darker. */
void func_L01_005179D0(Moby *moby) {
    f32 range, phase;
    s32 count, step, verts, period, i, j;
    u32 color;

    if (func_004535C0(D_00222C28, &moby->position, moby->f32_, 1.65f) == -1) {
        return;
    }
    range = distance(moby->position, D_002302C0[0]);
    if (range > 200.0f) {
        return;
    }
    if (D_003660F8[0]->moby == moby) {
        if (D_00222870 > 0.5f) {
            D_00222870 -= 0.05f;
        }
        if (D_0022286C > 64.0f) {
            D_0022286C -= 2.0f;
        }
    } else {
        if (D_00222870 < 1.0f) {
            D_00222870 += 0.05f;
        }
        if (D_0022286C < 128.0f) {
            D_0022286C += 2.0f;
        }
    }
    count = 16;
    step = 64 / count;
    color = 0xFFAA70;
    func_0044DBE0(&D_00222C10, 0x2B);
    func_0044D960(&D_00222C10, 0, 1, 1);
    period = (D_00222874 * 5 + 2) / 6;
    phase = (f32)(D_0021DE40 % period) / period;
    verts = (count + 1) * 2;
    for (i = 0; i < 3; i++) {
        f32 fade = 1.0f - fabs_asm(0.5f - phase) * 2.0f;
        vu0_q *points = D_00222C10;
        u32 *colors = D_00222C14;
        TexCoord *coords = D_00222C18;
        f32 middle = i * 0.2f;
        u32 color0 = color | ((s32)(D_0022286C * fade) << 24);
        u32 color1 = color | ((s32)(D_0022286C * 0.5f * fade) << 24);

        for (j = 0; j <= count; j++) {
            f32 y = D_003ACAC8[j * step];
            f32 x = D_003AC9C0[j * step];
            vu0_q way = vu0_turn(vu0_join(vu0_quad_floats(x, y), vu0_pair_const_q(0, 0)), moby->basis);

            points[0] = vu0_add_xyz(moby->position, vu0_scale_xyz(way, vu0_const_x(0x3F933333)));
            points[0] = vu0_add_z(points[0], vu0_float_x(phase * D_00222870 + 0.35f));
            points[1] = vu0_add_xyz(moby->position, vu0_scale_xyz(way, vu0_const_x(0x3FD33333)));
            points[1] = vu0_add_z(points[1], vu0_float_x(phase * D_00222870 + 0.25f));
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
        func_0044DFE0(&D_00222C10, verts, 1, 1);
        phase += 1.0f / 3.0f;
        if (phase > 1.0f) {
            phase -= 1.0f;
        }
    }
}
