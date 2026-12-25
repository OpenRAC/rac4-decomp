/* Not matching yet: BYTES 544/764 (159 words differ) (tools/try_func.py func_L10_003EE518 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x50];
    f32 f70;
    u8 pad74[0x4C];
    vu0_q basis[3];
} Moby;

typedef struct {
    f32 x, y, z;
} Point;

extern Point D_0039D5C0[2];
extern s32 func_00472560(s32);
extern void func_L10_003EE2D0(Moby *, vu0_q, vu0_q, f32, f32, f32, f32, f32, f32, s32, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The quaternion of a turn about an axis, half the angle given. */
static __inline__ void axis_quat_to(vu0_q *quat, vu0_q axis, f32 half) {
    *quat = vu0_axis_quat(axis, half);
}

/* The vector turned back by the quaternion. */
static __inline__ void turn_back_to(vu0_q *out, vu0_q v, const vu0_q *quat) {
    *out = vu0_spin_back(v, vu0_scale(*quat, vu0_root2_x()));
}

/* Now and then starts a jet at each of the moby's two vents, turned a little off its side axis. */
/* The side axis of a moby turned back about its front axis by twice the half angle. */
static __inline__ void aim_jet(vu0_q *dir, const vu0_q *m, f32 half) {
    vu0_q quat, view;
    view = m[0];
    vu0_normalize(&view);
    axis_quat_to(&quat, view, half);
    turn_back_to(dir, m[2], &quat);
}

void func_L10_003EE518(Moby *moby) {
    if (func_00472560(7) == 0) {
        const vu0_q *m = moby->basis;
        vu0_q dir;
        vu0_q turned = vu0_turn_xyz(vu0_scale_xyz(join(vu0_load_xy(D_0039D5C0[0].x, D_0039D5C0[0].y), vu0_load_z(D_0039D5C0[0].z)), vu0_load_x(moby->f70)), m);
        vu0_q position;
        aim_jet(&dir, m, 0.31410927f);
        position = vu0_add_xyz(turned, moby->position);
        func_L10_003EE2D0(moby, position, dir, moby->f70 * 46.0f, 0.1f, 0.1f, 0.1f, 0.1f, 0.5f, 1, 1);
    }
    if (func_00472560(7) == 0) {
        const vu0_q *m = moby->basis;
        vu0_q dir;
        vu0_q turned = vu0_turn_xyz(vu0_scale_xyz(join(vu0_load_xy(D_0039D5C0[1].x, D_0039D5C0[1].y), vu0_load_z(D_0039D5C0[1].z)), vu0_load_x(moby->f70)), m);
        vu0_q position;
        aim_jet(&dir, m, 1.7276009f);
        position = vu0_add_xyz(turned, moby->position);
        func_L10_003EE2D0(moby, position, dir, moby->f70 * 42.0f, 0.0f, 0.15f, 0.1f, 0.0f, 0.5f, 1, 1);
    }
}
