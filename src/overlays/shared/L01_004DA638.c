/* cflags: -mvu0-use-vf0-vf7 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    u8 pad00[8];
    f32 f08;
    f32 f0C;
    f32 f10;
    u8 pad14[4];
    u32 f18;
    u8 pad1C[4];
    vu0_q f20;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
} Moby;

extern vu0_q *D_00222B10;
extern u32 *D_00222B14;
extern TexCoord *D_00222B18;
extern s32 D_00220438;
extern f32 D_003AC9C0[];
extern f32 D_003ACAC8[];

extern void func_0011A518(void *, s32, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D938(void *, s32, s32, s32);
extern void func_0044D9E8(void *, s32, const void *, const void *, const void *, s32, s32);

/* The point v through the matrix m. */
static __inline__ vu0_q transform(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* The three rows of an object as a matrix. */
static __inline__ void place_matrix(vu0_q *m, const vu0_q *rows) {
    m[0] = rows[0];
    m[1] = rows[1];
    m[2] = rows[2];
    vu0_store_unit(&m[3]);
}

/* Draws the cone of light in front of a lamp: a ring of 17 pairs from near to far, then a fan from its middle. near and far are read before they are set, as on the disc: only their zw comes from here, xy from the ring. */
void func_L01_004DA638(Moby *moby, f32 start, f32 end) {
    TexCoord st;
    vu0_q m[4];
    vu0_q near, far, xy, center;
    Vars *vars;
    f32 radius;
    u32 color;
    vu0_q reach;
    vu0_q *points;
    u32 *colors;
    TexCoord *coords;
    const vu0_q *rows;
    s32 i;

    func_0011A518(&st, 0, sizeof(st));
    vars = moby->fAC;
    place_matrix(m, moby->fC0);
    m[3] = vars->f20;
    xy = vu0_pair_const_q(0, 0);
    near = vu0_set_zw(near, vu0_join(xy, vu0_pair_mixed(vars->f10 * start, 1.0f)));
    far = vu0_set_zw(far, vu0_join(xy, vu0_pair_mixed(vars->f10 * end, 1.0f)));
    radius = vars->f0C;
    if (end > 0.8f) {
        f32 t = (end - 0.8f) * 5.0f;

        t = t * t;
        t = 1.0f - t;
        radius *= t;
    }
    color = vars->f18 | 0xFF000000;
    func_0044D538(&D_00222B10, 0x16);
    rows = moby->fC0;
    reach = vu0_float_x(start);
    func_0044D2B8(&D_00222B10, 4, 1, 1);
    D_00220438 |= 1;
    points = D_00222B10;
    colors = D_00222B14;
    coords = D_00222B18;
    for (i = 0; i < 17; i++) {
        vu0_q ring = vu0_join(vu0_quad_floats(D_003ACAC8[i * 4] * radius, D_003AC9C0[i * 4] * radius), vu0_pair_const_q(0, 0));

        far = vu0_set_xy(far, ring);
        near = vu0_set_xy(near, ring);
        points[0] = transform(far, m);
        colors[0] = color;
        coords[0] = st;
        points[1] = transform(near, m);
        colors[1] = color;
        coords[1] = st;
        points += 2;
        colors += 2;
        coords += 2;
    }
    func_0044D938(&D_00222B10, 0x22, 1, 1);
    center = vu0_add_xyz(vars->f20, vu0_scale_xyz(vu0_scale_xyz(rows[2], vu0_load_x(vars->f10)), reach));
    points = D_00222B10;
    for (i = 0; i < 17; i++) {
        *points = center;
        points += 2;
    }
    func_0044D9E8(&D_00222B10, 0x21, D_00222B10 + 1, D_00222B14 + 1, D_00222B18 + 1, 1, 1);
}
