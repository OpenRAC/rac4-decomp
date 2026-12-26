/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s16 kind;
    u8 p2[0xE];
    vu0_q offset;
    u8 p20[0x10];
} Joint;

typedef struct {
    u8 p0[0x30];
    Joint joints[1];
} Skeleton;

typedef struct {
    vu0_q c[3];
    u8 p30[0x10];
} Pose;

typedef struct {
    u8 p0[0x58];
    Pose *poses;
    u8 joint_modifiers[0x64];
    vu0_q c[3];
} Moby;

extern u8 joint_transform_valid;
extern vu0_q D_00222460[];
extern Skeleton *moby_build_volumes(Moby *);

/* Turns the three rows of in by the rows of m; the result goes to out and to r. */
static __inline__ void turn_rows(vu0_q *out, vu0_q *r, const vu0_q *in, const vu0_q *m) {
    s32 acc;
    vu0_q a, b, c, x, y, z;
    a = in[0]; b = in[1]; c = in[2];
    x = m[0]; y = m[1]; z = m[2];
    r[0] = out[0] = vu0_turn_row(a, x, y, z, acc);
    r[1] = out[1] = vu0_turn_row(b, x, y, z, acc);
    r[2] = out[2] = vu0_turn_row(c, x, y, z, acc);
}

/* Transforms a point by a joint of a posed moby: the joint's matrix in the frame anim, turned by the
   moby's matrix, then offset. Returns 0 when there is no such joint. */
s32 moby_joint_transform_point(Moby *moby, vu0_q *out, const vu0_q *point, u8 joint, s16 anim)
{
    Skeleton *skeleton;
    Joint *joint_entry;
    Pose *pose;
    vu0_q offset;
    vu0_q m[3];

    joint_transform_valid = 0;
    if (joint == 0xFF || anim < 0 || moby == 0)
        return 0;
    skeleton = moby_build_volumes(moby);
    if (!skeleton)
        return 0;
    joint_entry = &skeleton->joints[joint];
    pose = 0;
    offset = 0;
    switch (joint_entry->kind) {
    case 0:
        pose = &moby->poses[anim];
        offset = joint_entry->offset;
        break;
    case 1:
        pose = &moby->poses[anim];
        offset = joint_entry->offset;
        break;
    }
    if (pose != 0) {
        m[0] = pose->c[0];
        m[1] = pose->c[1];
        m[2] = pose->c[2];
        turn_rows(D_00222460, m, m, moby->c);
        joint_transform_valid = 1;
        *out = vu0_turn(*point, m);
        *out = vu0_add_xyz(*out, offset);
    }
    return 1;
}
