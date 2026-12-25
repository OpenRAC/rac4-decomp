/* Not matching yet: BYTES 839/1548 (280 words differ) (tools/try_func.py func_L01_003CF980 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    u8 pad0[8];
    f32 f8;
    u8 padC[4];
    f32 f10;
    f32 f14;
    s32 f18;
    s32 f1C;
    u8 pad20[0x10];
    Vector f30;
} Vars;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Class;

typedef struct {
    u8 pad0[0x24];
    Class *f24;
    u8 pad28[0x48];
    f32 f70;
    u8 pad74[0x38];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    f32 x;
    f32 y;
} Pair;

extern vu0_q *D_00222B10[1];
extern s32 *D_00222B14[1];
extern Pair *D_00222B18[1];
extern u8 D_003AC8C0[];
extern u64 func_00448F98(s32, s32);
extern void func_0044D668(void *, u64);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044DAB0(void *, s32);

static __inline__ void set_colors(s32 color) {
    D_00222B14[0][0] = color;
    D_00222B14[0][1] = color;
    D_00222B14[0][2] = color;
    D_00222B14[0][3] = color;
}

static __inline__ s32 is_middle(s32 i) { return i == 1; }
static __inline__ s32 is_middle_b(s32 i) { if (i == 1) return 1; return 0; }
static __inline__ f32 pick(s32 i, f32 a, f32 b) { if (i == 1) return a; return b; }
 static __inline__ f32 clamp1(f32 v) { return v > 1.0f ? 1.0f : v; }
static __inline__ f32 clamp0(f32 v) { return v < 0.0f ? 0.0f : v; }
static __inline__ u8 *entry(u8 *table, s32 index) { return table + index * 0x20; }
/* Draws a sheet. */
void func_L01_003CF980(Moby *moby) {
    Vector point;
    Vars *vars = moby->vars;
    s32 shown = 0;
    f32 scale;
    f32 wide;
    f32 tall;
    s32 i;

    if (vars->f8 - 0.05f > 0.0f) {
        shown = 1;
    }
    if (vars->f8 + 0.05f > 0.0f && vars->f8 - 0.05f < 1.0f) {
        shown |= 2;
    }
    if (vars->f8 + 0.05f < 1.0f) {
        shown |= 4;
    }
    scale = moby->f70 / moby->f24->f24;
    point = vars->f30;
    wide = scale * 17.5f;
    tall = scale * 9.3f;
    point.q = vu0_add_xyz(point.q, vu0_scale_xyz(moby->basis[0], vu0_float_x(scale * 0.25f)));
    for (i = 0; i < 3; i++) {
        f32 from;
        f32 to;

        if (((shown >> i) ^ 1) & 1) {
            continue;
        }
        func_0044D668(&D_00222B10, func_00448F98(vars->f18, 1));
        func_0044D2B8(&D_00222B10, i != 1, 1, 1);
        set_colors(i == 1 ? 0x7F1F1F1F : vars->f1C);
        { Pair *p = D_00222B18[0]; f32 *at = &p[2].x; f32 u; if (i == 1) { u = 0.95f; *at = u; } else { u = 1.0f; *at = u; } p[0].x = *at; }
        D_00222B18[0][1].x = D_00222B18[0][3].x = i == 1 ? 0.05f : 0.0f;
        from = clamp0(vars->f8 - 0.05f);
        to = clamp1(vars->f8 + 0.05f);
        if (i == 0) {
            vu0_q top, low, side;

            D_00222B18[0][0].y = D_00222B18[0][1].y = vars->f10;
            D_00222B18[0][2].y = D_00222B18[0][3].y = from * vars->f14;
            top = vu0_add_xyz(point.q, vu0_scale_xyz(moby->basis[2], vu0_float_x(tall)));
            side = vu0_scale_xyz(moby->basis[1], vu0_float_x(wide));
            D_00222B10[0][0] = vu0_add_xyz(top, side);
            D_00222B10[0][1] = vu0_sub_xyz(top, side);
            low = vu0_add_xyz(point.q, vu0_scale_xyz(moby->basis[2], vu0_float_x((0.5f - from) * 2.0f * tall)));
            D_00222B10[0][2] = vu0_add_xyz(low, side);
            D_00222B10[0][3] = vu0_sub_xyz(low, side);
        } else if (is_middle(i)) {
            vu0_q top, low, side;

            D_00222B18[0][0].y = D_00222B18[0][1].y = from * vars->f14;
            D_00222B18[0][2].y = D_00222B18[0][3].y = to * vars->f14;
            top = vu0_add_xyz(point.q, vu0_scale_xyz(moby->basis[2], vu0_float_x((0.5f - from) * 2.0f * tall)));
            side = vu0_scale_xyz(moby->basis[1], vu0_float_x(wide));
            D_00222B10[0][0] = vu0_add_xyz(top, side);
            D_00222B10[0][1] = vu0_sub_xyz(top, side);
            low = vu0_add_xyz(point.q, vu0_scale_xyz(moby->basis[2], vu0_float_x((0.5f - to) * 2.0f * tall)));
            D_00222B10[0][2] = vu0_add_xyz(low, side);
            D_00222B10[0][3] = vu0_sub_xyz(low, side);
        } else {
            vu0_q top, low, side, axis;

            D_00222B18[0][0].y = D_00222B18[0][1].y = to * vars->f14;
            D_00222B18[0][2].y = D_00222B18[0][3].y = vars->f14;
            top = vu0_add_xyz(point.q, vu0_scale_here(moby->basis[2], vu0_float_x((0.5f - to) * 2.0f * tall)));
            side = vu0_scale_here(moby->basis[1], vu0_float_x(wide));
            low = vu0_sub_xyz(point.q, vu0_scale_here(moby->basis[2], vu0_float_x(tall)));
            D_00222B10[0][0] = vu0_add_xyz(top, side);
            D_00222B10[0][1] = vu0_sub_xyz(top, side);
            D_00222B10[0][2] = vu0_add_xyz(low, side);
            D_00222B10[0][3] = vu0_sub_xyz(low, side);
        }
        func_0044DAB0(&D_00222B10, 1);
    }
    func_0044D538(&D_00222B10, 0x1C);
    func_0044D2B8(&D_00222B10, 0, 1, 1);
    set_colors(0x0AFFFFFF);
    {
        Pair *from = (Pair *)entry(D_003AC8C0, 1);
        vu0_q up, top, low, side;
        s32 j;

        for (j = 0; j < 4; j++) {
            D_00222B18[0][j].x = from[j].x;
            D_00222B18[0][j].y = from[j].y * 2.2f;
        }
        up = vu0_scale_xyz(moby->basis[2], vu0_float_x(tall));
        side = vu0_scale_xyz(moby->basis[1], vu0_float_x(wide));
        top = vu0_add_xyz(point.q, up);
        D_00222B10[0][0] = vu0_add_xyz(top, side);
        D_00222B10[0][1] = vu0_sub_xyz(top, side);
        low = vu0_sub_xyz(point.q, up);
        D_00222B10[0][2] = vu0_add_xyz(low, side);
        D_00222B10[0][3] = vu0_sub_xyz(low, side);
    }
    func_0044DAB0(&D_00222B10, 1);
}
