/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"

typedef struct {
    u8 pad0[0x4E];
    u8 f4E;
    u8 pad4F[5];
    s32 f54;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *fAC;
} Moby;

typedef struct {
    u8 pad0[0x20];
    s32 *f20;
    u8 pad24[0xC];
} Path;

typedef struct {
    u8 pad0[0x20];
    Path paths[1];
} Paths;

typedef struct {
    vu0_q m[4];
    u8 pad40[0x3C];
    f32 f7C;
} Cuboid;

extern vu0_q D_003A0C90[];

Moby *D_00220B70 = 0;
s32 D_00220B78 = 0;
u8 D_00220B7C = 0;
u8 D_00220B7D = 0;
f32 D_00220BA4 = 10.0f;
vu0_q *D_00220BB0 = D_003A0C90;
extern Paths *D_00222C18;
extern Cuboid *level_cuboids;
extern s32 D_00390250[];
extern f32 D_00390350[];
extern u8 D_00390450[];

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Finds the box of the current path that a point is far enough into and gives the plane of its face. */
s32 func_L01_003CE868(s32 corner, vu0_q *plane) {
    Vars *vars = D_00220B70->fAC;
    Path *path;
    s32 side;
    s32 i;

    *plane = join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0, 0x3F800000));
    if (vars->f4E != 0) {
        if (D_00220B7C == 0) {
            return 0;
        }
        side = 1;
    } else {
        if (D_00220B7D == 0) {
            return 0;
        }
        side = 0;
    }
    path = &D_00222C18->paths[vars->f54];
    for (i = 0; i < D_00220B78; i++) {
        Cuboid *box = &level_cuboids[path->f20[D_00390250[i]]];

        if (D_00390450[i] == side) {
            f32 reach = D_00220BA4 + box->f7C;

            if (!(reach * reach < D_00390350[i])) {
                s32 acc;
                vu0_q unit;
                vu0_q pos = vu0_turn_point_acc(D_00220BB0[corner], box->m[0], box->m[1], box->m[2],
                                               box->m[3], acc);

                unit = box->m[0];
                vu0_normalize_sum(&unit, vu0_sum_acc(vu0_mul(unit, unit), vu0_ones(), acc));
                *plane = vu0_set_w(unit, vu0_from_quad(vu0_w_float(dot(unit, pos) * -1024.0f)));
                return 1;
            }
        }
    }
    return 0;
}
