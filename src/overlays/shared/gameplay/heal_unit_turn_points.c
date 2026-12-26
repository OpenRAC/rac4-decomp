/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x1F];
    u8 count;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern vu0_q heal_unit_trail_offsets[];
extern vu0_q heal_unit_trail_axes[];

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

/* A vector scaled to a length in place. */
static __inline__ void set_length(vu0_q *v, f32 length) {
    *v = vu0_resize_copy(*v, length);
}

/* Turns the object's points around their own axes and keeps each a quarter unit long. */
void heal_unit_turn_points(Moby *moby) {
    Vars *vars = moby->vars;
    s32 i;

    for (i = 0; i < vars->count; i++) {
        turn_about(&heal_unit_trail_offsets[i], heal_unit_trail_offsets[i], heal_unit_trail_axes[i], 0.2f);
        set_length(&heal_unit_trail_offsets[i], 0.25f);
    }
}
