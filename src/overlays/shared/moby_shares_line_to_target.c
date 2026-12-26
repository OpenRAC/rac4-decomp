/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x1D8];
    void *target;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

extern vu0_q *moby_pvar_header_word0c(void *);

static __inline__ f32 length2_xy(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_xy(vu0_square(v));

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), &saved[0]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The unit vector on the ground plane that leads from one place to another. */
static __inline__ void flat_direction(vu0_q *v, vu0_q to, vu0_q from) {
    *v = vu0_sub_xyz(to, from);
    *v = vu0_set_z(*v, vu0_const_x(0));
    vu0_unit_xy(v);
}

/* Whether an object and another one near its target see the target in about the same direction. */
s32 moby_shares_line_to_target(Moby *moby, Moby *other) {
    vu0_q target = *moby_pvar_header_word0c(moby->vars->target);
    vu0_q from_self, from_other;

    if (length2_xy(vu0_sub_xyz(target, other->position)) > 25.0f) {
        return 0;
    }
    flat_direction(&from_self, target, moby->position);
    flat_direction(&from_other, target, other->position);
    if (dot(from_self, from_other) < 0.5f) {
        return 0;
    }
    return 1;
}
