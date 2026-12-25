/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct Model {
    u8 pad0[0x24];
    f32 f24;
} Model;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[4];
    Model *f24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0x12];
    f32 f48;
    u8 pad4C[0x24];
    f32 f70;
    u8 pad74[0x4C];
    vu0_q fC0[3];
} Moby;

typedef struct Attachment {
    u8 pad0[0x32];
    u8 f32;
    u8 pad33[0x29];
    Moby *f5C;
    s32 f60;
    u8 pad64[0x6C];
    f32 fD0;
    f32 fD4;
} Attachment;

extern f32 angle_sub(f32, f32);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern void func_004700C8(Moby *, s32 *, s32 *, s32 *);
extern void func_004700B0(Moby *, s32, s32, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);
    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* A vector turned around an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;
    axis_quat(&quat, axis, angle);
    *out = vu0_spin_back(in, vu0_scale(quat, vu0_root2_x()));
}

/* Cross product, up x side. */
static __inline__ vu0_q cross(vu0_q up, vu0_q side) {
    return vu0_cross_xyz(side, up, side);
}

/* Places the carried object at a joint of its owner, turned by an angle, and gives it the owner's scale and colour. */
void moby_update_held_moby(Moby *owner, Attachment *motion) {
    vu0_q m[4];
    s32 r, g, b;
    f32 angle;

    angle = angle_sub(motion->fD4, motion->fD0);
    moby_joint_world_matrix(owner, motion->f60, m);
    turn_about(&m[0], m[0], m[2], angle);
    m[1] = cross(m[2], m[0]);
    if (motion->f5C->f34 & 0x8000) {
        m[1] = vu0_scale_xyz(m[1], vu0_const_x(0xBF800000));
    }
    motion->f5C->f10 = m[3];
    {
        vu0_q *rows = motion->f5C->fC0;
        rows[0] = m[0];
        rows[1] = m[1];
        rows[2] = m[2];
    }
    motion->f5C->f70 = motion->f5C->f24->f24 * (owner->f70 / owner->f24->f24);
    if (owner->f34 & 1) {
        motion->f5C->f34 |= 1;
    } else {
        motion->f5C->f34 &= 0xFFFE;
    }
    func_004700C8(owner, &r, &g, &b);
    func_004700B0(motion->f5C, r, g, b);
    if (motion->f32 != 0) {
        motion->f5C->f48 = owner->f48;
    }
}
