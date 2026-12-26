/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x48];
    u32 joint_layer_handle;
} JointLayerOwnerVars;

typedef struct {
    u8 pad0[0xAC];
    JointLayerOwnerVars *pvars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad0[0x10];
    vu0_q rotation_quat;
    u8 pad20[0x30];
} JointLayer;

extern JointLayer *func_L01_00636D50(u32);
extern void matrix_to_quaternion(vu0_q *, vu0_q *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* The direction at right angles to the up axis and another direction. */
static __inline__ vu0_q cross_up(vu0_q v) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return vu0_cross_xyz(v, up[0], v);
}

/* Three rows that face a direction. */
static __inline__ void face(vu0_q *m, vu0_q dir) {
    vu0_q side = unit_of(cross_up(dir));

    m[0] = dir;
    m[1] = side;
    m[2] = vu0_cross_xyz(side, dir, side);
}

/* Gives the record that an object belongs to the orientation of a direction, and works out where the object's joint is. */
void moby_orient_record_to_dir(Moby *moby, const vu0_q *dir) {
    JointLayer *record = func_L01_00636D50(moby->pvars->joint_layer_handle);
    vu0_q m[3], joint;

    if (record == 0) {
        return;
    }
    face(m, *dir);
    matrix_to_quaternion(&record->rotation_quat, m);
    moby_joint_world_position(moby, 0, &joint);
    vu0_turn_open(*dir, moby->basis);
}
