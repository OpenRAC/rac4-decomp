/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    void *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
    vu0_q fF0;
} Moby;

extern f32 math_cos(f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;
    vu0_q *unit = &r;

    r = v;
    vu0_normalize(unit);
    return r;
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), saved);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* A vector without its height. */
static __inline__ vu0_q flat(vu0_q v) {
    return vu0_set_z(v, vu0_const_x(0));
}

/* Whether one of three kinds of object lies within 45 degrees of another one's facing, in front or behind. */
s32 node_turret_is_in_line(Moby *moby, Moby *other) {
    if (other->class_id == 0x1A63 || other->class_id == 0x2555 || other->class_id == 0x2556) {
        vu0_q zero = vu0_const_x(0);
        vu0_q direction = flat(vu0_sub_xyz(other->position, moby->position));
        vu0_q facing;
        f32 along;

        direction = unit_of(direction);
        facing = flat(moby->basis[0]);
        along = fabs_asm(dot(facing, direction));
        if (math_cos(0.785398f) < along) {
            return 1;
        }
    }
    return 0;
}
