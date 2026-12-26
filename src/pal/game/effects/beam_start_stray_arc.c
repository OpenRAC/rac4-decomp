/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct StrayArcOwnerVars StrayArcOwnerVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    vu0_q f20[3];
    u8 pad50[0x5C];
    StrayArcOwnerVars *pvars;
} Moby;

struct StrayArcOwnerVars {
    Moby *source_moby;
    u8 pad4[8];
    Moby *target_moby;
};

typedef struct {
    vu0_q f0, position, f20, f30;
} BeamEnd;

typedef struct {
    vu0_q point;
    vu0_q f10;
    vu0_q normal;
} CollisionHit;

typedef struct {
    vu0_q q;
} Vector;

extern CollisionHit coll_hit_point;
extern s32 timer_tick_byte(void *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void beam_end_set_velocity(BeamEnd *, s32, vu0_q, vu0_q, f32, f32);

/* A direction scaled to a random length. */
static __inline__ vu0_q reach(vu0_q way, f32 low, f32 high) {
    return vu0_scale_xyz(way, vu0_float_x(rand_range_pal(low, high)));
}

/* A point moved a random way along two axes. */
static __inline__ vu0_q spread(const vu0_q *point, const vu0_q *axes) {
    vu0_q side = reach(axes[0], -0.4f, 3.0f);
    vu0_q middle = vu0_add_xyz(*point, side);

    side = reach(axes[1], -1.5f, 1.5f);
    return vu0_add_xyz(middle, side);
}

/* Starts a new beam from a point to a random place on the object it is tied to, when its timer has run out. */
void beam_start_stray_arc(Moby *moby, BeamEnd *ends, vu0_q point, u8 *count, void *timer) {
    StrayArcOwnerVars *state = moby->pvars;
    Vector from, to;
    vu0_q normal, start, place;

    ends[0].position = point;
    if (timer_tick_byte(timer) == 0) {
        return;
    }
    if (*count != 0) {
        return;
    }
    {
        Moby *target = state->target_moby;
        vu0_q *axes;

        *count = (rand_int_pal(10, 20) * 5 + 2) / 6;
        if (state->source_moby != 0) {
            moby_joint_world_position_pal(state->source_moby, rand_int_pal(0, 2), &point);
        }
        axes = target->f20;
        from.q = spread(&point, axes);
        to.q = vu0_add_xyz(from.q, vu0_scale_xyz(axes[2], vu0_const_x(0xC0A00000)));
        from.q = vu0_add_xyz(from.q, vu0_scale_xyz(axes[2], vu0_const_x(0x40A00000)));
        if (coll_test_line(&from.q, &to.q, 2, state->target_moby, 0) != 0) {
            CollisionHit *hit = &coll_hit_point;

            from.q = point;
            to.q = hit->point;
            coll_test_line(&from.q, &to.q, 2, state->target_moby, 0);
            normal = hit->normal;
            place = hit->point;
            vu0_normalize(&normal);
        } else {
            normal = axes[2];
            place = to.q;
        }
    }
    ends[1].position = place;
    if (state->source_moby != 0) {
        start = state->source_moby->position;
    } else {
        moby_joint_world_position_pal(moby, 1, &start);
    }
    beam_end_set_velocity(ends, 0, point, start, 1.3f, -1.0f);
    beam_end_set_velocity(ends, 1, vu0_add_xyz(place, normal), place, 1.25f, -0.25f);
}
