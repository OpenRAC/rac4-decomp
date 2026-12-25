/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x9B];
    s16 uid;
} StreakMoby;
typedef struct {
    StreakMoby *moby;
    s32 joint;
    s32 moby_uid;
    f32 width;
} StreakVars;
typedef struct {
    u8 pad0[0x10];
    vu0_q head;
    vu0_q tail;
    StreakVars vars;
} StreakParticle;
extern f32 rand_range(f32, f32);
extern void moby_joint_world_position(StreakMoby *, s32, vu0_q *);
extern void particle_free(StreakParticle *);

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

static __inline__ f32 distance(const vu0_q *a, const vu0_q *b) {
    vu0_q to = *b;

    return length(vu0_sub_xyz(*a, to));
}

/* The point of the moby that the streak starts at. */
static __inline__ void find_point(StreakVars *data, vu0_q *out) {
    if (data->joint > 0) {
        moby_joint_world_position(data->moby, data->joint, out);
    } else {
        *out = data->moby->position;
    }
}

/* Keeps the head on the object's point with a flickering width and drags the tail at most 1.5 behind it. */
void particle_update_moby_streak(StreakParticle *p) {
    StreakVars *vars = &p->vars;
    StreakMoby *moby = vars->moby;
    vu0_q tail_offset;
    f32 width;
    f32 tail_w;

    if (moby == 0 || moby->uid != vars->moby_uid || moby->state == 0xFE || moby->state == 0xFD) {
        particle_free(p);
        return;
    }
    width = vars->width * rand_range(0.5f, 1.0f);
    tail_w = vu0_lane_w(p->tail);
    tail_offset = p->head;
    find_point(vars, &p->head);
    if (distance(&p->head, &p->tail) > 1.5f) {
        tail_offset = vu0_sub_xyz(tail_offset, p->head);
        tail_offset = vu0_resize_at(&tail_offset, 1.5f);
        p->tail = vu0_add_xyz(p->head, tail_offset);
    }
    p->head = vu0_set_w(p->head, vu0_w_float(width));
    p->tail = vu0_set_w(p->tail, vu0_w_float(tail_w));
}
