/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct Model {
    u8 pad0[0x24];
    f32 scale;
} Model;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Model *class_data;
    u8 pad28[0xC];
    u16 mode_flags;
    u8 pad36[0x12];
    f32 anim_speed;
    u8 pad4C[0x24];
    f32 scale;
    u8 pad74[0x4C];
    vu0_q basis[3];
} Moby;

typedef struct Attachment {
    u8 pad0[0x32];
    u8 jump_state;
    u8 pad33[0x29];
    Moby *held_moby;
    s32 held_joint;
    u8 pad64[0x6C];
    f32 move_yaw;
    f32 facing_yaw;
} Attachment;

extern f32 angle_sub(f32, f32);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern void moby_get_rgb(Moby *, s32 *, s32 *, s32 *);
extern void moby_set_rgb(Moby *, s32, s32, s32);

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

    angle = angle_sub(motion->facing_yaw, motion->move_yaw);
    moby_joint_world_matrix(owner, motion->held_joint, m);
    turn_about(&m[0], m[0], m[2], angle);
    m[1] = cross(m[2], m[0]);
    if (motion->held_moby->mode_flags & 0x8000) {
        m[1] = vu0_scale_xyz(m[1], vu0_const_x(0xBF800000));
    }
    motion->held_moby->position = m[3];
    {
        vu0_q *rows = motion->held_moby->basis;
        rows[0] = m[0];
        rows[1] = m[1];
        rows[2] = m[2];
    }
    motion->held_moby->scale = motion->held_moby->class_data->scale * (owner->scale / owner->class_data->scale);
    if (owner->mode_flags & 1) {
        motion->held_moby->mode_flags |= 1;
    } else {
        motion->held_moby->mode_flags &= 0xFFFE;
    }
    moby_get_rgb(owner, &r, &g, &b);
    moby_set_rgb(motion->held_moby, r, g, b);
    if (motion->jump_state != 0) {
        motion->held_moby->anim_speed = owner->anim_speed;
    }
}
