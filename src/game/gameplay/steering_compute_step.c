/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
} Moby;
typedef struct {
    u8 state;
    f32 radius;
    s32 flags;
} Info;

extern Info *moby_get_target_info(Moby *);

static inline f32 dot(vu0_q a, vu0_q b)
{
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), saved);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static inline f32 dot_xy(vu0_q a, vu0_q b)
{
    vu0_q saved[1];
    vu0_q sum = vu0_sum_xy(vu0_mul(a, b));

    saved[0] = sum;
    return vu0_read_x(sum);
}

static inline s32 is_less(f32 a, f32 b)
{
    s32 less = 1;

    if (!(a < b)) {
        less = 0;
    }
    return (u8)less;
}

/* Whether v is shorter than the root of range; without in_space only its level part counts. */
static inline s32 is_within(vu0_q v, f32 range, s32 in_space)
{
    f32 squared;

    if (in_space) {
        squared = dot(v, v);
    } else {
        squared = dot_xy(v, v);
    }
    return is_less(squared, range);
}

static inline void add_to(vu0_q *v, vu0_q other)
{
    *v = vu0_add_xyz(*v, other);
}

/*
 * Works out the step from pos towards goal: away from (or, with flag 0x10, towards) the obstacles of the list, plus sideways past
 * those that reach over pos, plus speed towards the goal itself. Returns 1 when the goal is closer than reach.
 * Without in_space the step stays level.
 */
s32 steering_compute_step(vu0_q *step, vu0_q *goal, vu0_q *pos, Moby **list, s32 count, f32 reach, f32 speed, Moby *self, s32 in_space)
{
    vu0_q toward, away, side;
    f32 range;
    s32 i;

    *step = 0;
    toward = vu0_sub_xyz(*goal, *pos);
    if (!in_space) {
        toward = vu0_set_z(toward, vu0_const_x(0));
    }
    range = reach * reach;
    for (i = 0; i < count; i++) {
        Moby *moby = list[i];
        Info *info;
        f32 squared, push, size, bend;

        if (moby == 0 || moby == self) {
            continue;
        }
        info = moby_get_target_info(moby);
        if (info == 0) {
            continue;
        }
        away = vu0_sub_xyz(*pos, moby->pos);
        squared = dot(away, away);
        if (squared > info->radius * 32.0f || squared <= 0.0f) {
            continue;
        }
        push = info->radius / squared;
        if (info->flags & 1) {
            if (info->flags & 0x10) {
                push = -push;
            }
        }
        add_to(step, vu0_resize_at(&away, push));
        if (!(info->flags & 1) || info->state != 0) {
            continue;
        }
        if (is_less(dot(away, away), info->radius * info->radius)) {
            vu0_q ahead = toward;
            vu0_q turned;
            s32 acc;

            size = __builtin_fabsf(push);
            turned = vu0_cross_acc(ahead, away, ahead, acc);
            side = away;
            side = vu0_cross_on_acc(side, turned, side, acc);
            if (dot(side, toward) < 0.0f) {
                bend = -size * 0.15f;
            } else {
                bend = size * 0.15f;
            }
            add_to(step, vu0_resize_at(&side, bend));
        }
    }
    if (in_space) {
        if (is_within(toward, range, in_space)) {
            return 1;
        }
        add_to(step, vu0_resize_at(&toward, speed));
    } else {
        if (is_within(toward, range, in_space)) {
            return 1;
        }
        add_to(step, vu0_resize_xy(&toward, speed));
        *step = vu0_set_z(*step, vu0_const_x(0));
    }
    return 0;
}
