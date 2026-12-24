/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 color;
    u8 pad04[4];
    f32 f08;
    u8 pad0C[0x20];
} Ring;

typedef struct {
    s32 f00;
    u8 pad04[8];
    f32 f0C;
    s16 f10;
    s16 f12;
    s16 f14;
    u8 pad16[6];
    f32 f1C;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    f32 u;
    f32 v;
} Spot;

extern s32 D_0021DDB8;
extern s32 D_0021E824;
extern struct {
    vu0_q *value;
} D_00222B10;
extern struct {
    s32 *value;
} D_00222B14;
extern struct {
    Spot *value;
} D_00222B18;
extern s32 D_00222B28[2];
extern vu0_q D_002301C0;
extern Ring D_003AB440[2];
extern Ring D_003AB498[5];
extern s32 D_003BDC60[][4];

extern vu0_q D_003AB380[12];

s32 D_002221F8 = 0x16;
f32 D_002221FC = 16.0f;
f32 D_00222200 = 32.0f;
s32 D_00222204 = 16;
s32 D_00222208 = 8;
f32 D_0022220C = 0.6f;
f32 D_00222210 = 1.75f;
vu0_q *D_00222214 = D_003AB380;

extern void func_0011A518(void *, s32, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D938(void *, s32, s32, s32);
extern s32 func_00453C68(s32, s32, f32);
extern s32 func_004756A8(s32, s32, f32);
extern f32 func_004756D0(f32, f32, f32);
extern void func_L01_00555628(void *, vu0_q *, Ring *, s32, s32, f32, f32, s32, s32, s32);

/* The three color bytes doubled, each at most 0xFF. */
static __inline__ s32 doubled(s32 color) {
    s32 rgb = color & 0xFFFFFF;
    s32 rest = color & 0xFF000000;
    s32 high = rgb & 0x808080;

    rgb = (rgb << 1) | ((0x808080 - (high >> 7)) ^ 0x808080);
    return rest | rgb;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* The cross product of two vectors, scaled to length 1. */
static __inline__ void unit_cross(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q first = *a;
    vu0_q r = vu0_cross_xyz(*b, first, *b);

    vu0_normalize(&r);
    set_vec(out, &r);
}

/* Draws the rings of a light, far away as flat sprites and near as round bands. */
void func_L01_004D7688(Moby *moby) {
    vu0_q matrix[4];
    Vars *vars = moby->vars;
    Ring *rings;
    s32 sides;
    s32 mode;
    s32 i;
    s32 color;
    s32 column = 2;

    {
        vu0_q saved[1];

        matrix[0] = saved[0] = vu0_rotated_axis();
    }
    matrix[1] = moby->basis[0];
    matrix[2] = moby->basis[1];
    matrix[3] = moby->position;
    if (D_0021E824 == 1 && vars->f12 != 10 && vars->f0C > 0.005f && vars->f0C < 0.995f) {
        s32 alpha;
        s32 kind;
        f32 slow;
        f32 fast;

        D_003AB498[1].f08 = func_004756D0(3.5f, 2.25f, vars->f0C);
        D_003AB498[2].f08 = func_004756D0(7.5f, 1.5f, vars->f0C);
        D_003AB498[3].f08 = func_004756D0(10.0f, 1.455f, vars->f0C);
        D_003AB498[4].f08 = func_004756D0(16.0f, 1.41f, vars->f0C);
        if (vars->f0C > 1.0f) {
            alpha = 0xFF;
        } else {
            alpha = func_004756A8(0, 0xFF, vars->f0C);
        }
        alpha = alpha << 24;
        switch (vars->f12) {
        case 1:
            color = 0x80;
            kind = 0x5E;
            break;
        case 0:
            color = 0x800000;
            kind = 0x5F;
            break;
        default:
            color = 0x700070;
            kind = 0x5D;
            break;
        }
        D_003AB498[0].color = color;
        D_003AB498[4].color = color;
        D_003AB498[3].color = D_003AB498[2].color = D_003AB498[1].color = color | alpha;
        fast = (D_0021DDB8 % 30) / 30.0f;
        slow = (D_0021DDB8 % 60) / 60.0f;
        func_L01_00555628(D_00222B28, matrix, D_003AB498, 5, kind, fast, slow, 0, 8, 1);
    }
    {
        vu0_q offset = vu0_sub_xyz(D_002301C0, moby->position);
        vu0_q saved[1];
        f32 distance = vu0_read_x(saved[0] = vu0_sum_xy(vu0_mul(offset, offset)));

        if (distance > D_00222200 * D_00222200) {
            sides = 0;
        } else if (distance > D_002221FC * D_002221FC) {
            sides = D_00222208;
        } else {
            sides = D_00222204;
        }
    }
    rings = D_003AB440;
    if (D_0021E824 == 1) {
        color = D_003BDC60[vars->f10][column];
        if (vars->f14 != 0) {
            color = func_00453C68(color, 0x505050, 0.75f);
        }
    } else if (vars->f0C >= 1.0f) {
        color = 0x204080;
    } else {
        color = func_00453C68(0x10204080, 0x204080, vars->f0C);
    }
    rings[0].color = color + vars->f00;
    if (D_0021E824 == 1) {
        color = D_003BDC60[vars->f10][column + 1];
        if (vars->f14 != 0) {
            color = func_00453C68(color, 0x505050, 0.75f);
        }
    } else if (vars->f0C >= 1.0f) {
        color = 0x204080;
    } else {
        color = func_00453C68(0x10204080, 0x204080, vars->f0C);
    }
    rings[1].color = color + vars->f00;
    if (vars->f1C > 0.0f) {
        rings[0].color = func_00453C68(rings[0].color, 0xFF000000, vars->f1C);
        rings[1].color = func_00453C68(rings[1].color, 0xFFFFFFFF, vars->f1C);
        mode = 1;
    } else if (vars->f1C < 0.0f) {
        rings[0].color = func_00453C68(rings[0].color, 0xA0000000, -vars->f1C);
        rings[1].color = func_00453C68(rings[1].color, 0xA0202020, -vars->f1C);
        mode = 0;
    } else {
        mode = 0;
    }
    if (sides != 0) {
        for (i = 0; i < 2; i++) {
            rings[i].color = doubled(rings[i].color);
        }
        func_L01_00555628(D_00222B28, matrix, rings, 2, 0x16, 0.0f, 0.0f, mode, sides, 0);
    } else {
        vu0_q toward;
        s32 alpha = (s32)(((rings[0].color >> 24) & 0xFF) * D_00222210);
        s32 other = (s32)((rings[1].color >> 24) * D_0022220C);

        alpha = alpha < 0x100 ? alpha : 0xFF;
        rings[1].color = (rings[1].color & 0xFFFFFF) | (other << 24);
        rings[0].color = (rings[0].color & 0xFFFFFF) | (alpha << 24);
        toward = unit_of(vu0_sub_xyz(moby->position, D_002301C0));
        {
            vu0_q *side = &matrix[1];

            unit_cross(side, &moby->basis[2], &toward);
        }
        {
            vu0_q *up = &matrix[2];

            unit_cross(up, &matrix[0], &matrix[1]);
        }
        func_0044D538(&D_00222B10, D_002221F8);
        func_0044D2B8(&D_00222B10, mode, 1, 1);
        {
            Spot spot;
            vu0_q saved[1];

            func_0011A518(&spot, 0, sizeof(spot));
            for (i = 0; i < 12; i++) {
                D_00222B18.value[i] = spot;
                D_00222B14.value[i] = rings[i & 1].color;
                D_00222B10.value[i] = saved[0] = __extension__({ vu0_turn4(D_00222214[i], matrix); });
            }
        }
        D_00222B14.value[0] = (D_00222B14.value[0] & 0xFFFFFF) | ((D_00222B14.value[0] >> 3) & 0x1F000000);
        D_00222B14.value[1] = (D_00222B14.value[1] & 0xFFFFFF) | ((D_00222B14.value[1] >> 3) & 0x1F000000);
        D_00222B14.value[10] = D_00222B14.value[0];
        D_00222B14.value[11] = D_00222B14.value[1];
        D_00222B14.value[2] = (D_00222B14.value[2] & 0xFFFFFF) | ((s32)(((D_00222B14.value[2] >> 24) & 0xFF) * 0.75f) << 24);
        D_00222B14.value[3] = (D_00222B14.value[3] & 0xFFFFFF) | ((s32)(((D_00222B14.value[3] >> 24) & 0xFF) * 0.75f) << 24);
        D_00222B14.value[8] = D_00222B14.value[2];
        D_00222B14.value[9] = D_00222B14.value[3];
        func_0044D938(&D_00222B10, 12, 1, 1);
    }
}
