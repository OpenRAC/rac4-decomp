/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x80];
    vu0_q hero_position;
} Object;

typedef struct {
    u8 pad0[0x250];
    vu0_q f250;
} Player;

extern Player *func_0053CC88(Object *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), saved);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Takes the part along a direction out of a vector. */
static __inline__ void flatten(vu0_q *v, vu0_q direction) {
    vu0_q part = vu0_scale_xyz(direction, vu0_float_x(dot(direction, *v)));

    *v = vu0_sub_xyz(*v, part);
}

/* Takes the part along the line between two objects out of the player's velocity. */
void hero_cancel_speed_along_line(Object *a, Object *b) {
    vu0_q direction = unit_of(vu0_sub_xyz(a->hero_position, b->position));
    flatten(&func_0053CC88(b)->f250, direction);
}
