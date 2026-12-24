/* Not matching yet: SIZE ours 1452 / disc 1468 (tools/try_func.py func_L01_003D38E0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s16 f00;
    s16 f02;
    s32 f04;
    u8 pad08[4];
    u8 f0C;
    u8 pad0D;
    u8 f0E;
    u8 pad0F[9];
    s32 f18;
    s32 f1C;
    u8 pad20[0x30];
    vu0_q centre;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x10];
    u8 update_dist;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x98 - 0x36];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[8];
    struct Moby *owner;
    u8 padBC[4];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern void func_00473A88(void *, s32, s32);
extern Moby *D_00222C00;
s32 D_00220C40 = 0;
s32 D_00220C44 = 0;
extern vu0_q D_00390490[8];
extern vu0_q D_00390510[8];

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ vu0_q cross(const vu0_q *a, const vu0_q *b) {
    return vu0_cross_xyz(*b, *a, *b);
}

static __inline__ void offset(vu0_q *out, const vu0_q *from, const vu0_q *axis) {
    vu0_q v = vu0_scale_xyz(*axis, vu0_const_x(0x3F000000));

    *out = vu0_add_xyz(*from, v);
}

void func_L01_003D38E0(Moby *moby) {
    Vars *vars;
    vu0_q *rows = moby->basis;

    moby->f98 = 0;
    vars = moby->vars;
    moby->flags |= 0x41;
    if (moby->owner != 0) {
        moby->position = moby->owner->position;
        *(vu0_q *)moby->angle = *(vu0_q *)moby->owner->angle;
    }
    offset(&vars->centre, &moby->position, &rows[2]);

    vars->f02 = -1;
    vars->f04 = -1;
    vars->f18 = 0;
    vars->f0C = 0;
    vars->f1C = 0;
    vars->f0E = 0;
    vars->f00 = -1;
    if (D_00222C00 == 0) {
        D_00222C00 = moby;
        D_00220C40 = 0;
        D_00220C44 = 0;
        moby->update_dist = 0xFF;
        euler_basis(moby, moby->angle);
        D_00390490[0] = vu0_resize(rows[0], 0.25f);
        D_00390510[0] = rows[2];
        D_00390490[1] = vu0_resize(rows[1], 0.25f);
        D_00390510[1] = rows[0];
        D_00390490[2] = vu0_resize(rows[2], 0.25f);
        D_00390510[2] = rows[1];
        D_00390490[3] = vu0_resize_copy(vu0_add_xyz(rows[0], rows[2]), 0.25f);
        D_00390510[3] = cross(&rows[1], &D_00390490[3]);
        D_00390490[4] = vu0_resize_copy(vu0_add_xyz(rows[0], rows[1]), 0.25f);
        D_00390510[4] = cross(&rows[2], &D_00390490[4]);
        D_00390490[5] = vu0_resize_copy(vu0_sub_xyz(rows[1], rows[2]), 0.25f);
        D_00390510[5] = cross(&rows[0], &D_00390490[5]);
        D_00390490[6] = vu0_resize_copy(vu0_sub_xyz(rows[0], rows[2]), 0.25f);
        D_00390510[6] = cross(&rows[1], &D_00390490[6]);
        D_00390490[7] = vu0_resize_copy(vu0_sub_xyz(rows[0], rows[1]), 0.25f);
        D_00390510[7] = cross(&rows[2], &D_00390490[7]);
    }
    func_00473A88(moby, 1, -1);
}
