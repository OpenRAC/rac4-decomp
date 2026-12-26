/* cflags: @stackargs @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "stack_args.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} Class;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x24 - 0x21];
    Class *class_;
    u8 pad28[0x70 - 0x28];
    f32 size;
    u8 pad74[0xBE - 0x74];
    u8 entered;
} Moby;

typedef struct {
    u8 pad0[0x30];
    Moby *target;
    u8 pad34[0x3A - 0x34];
    s16 time;
    s16 age;
} Vars;

typedef struct {
    u8 pad0[0x5C];
    Moby *moby;
} Owner;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[0x20 - 0x1C];
    vu0_q point;
} Hit;

extern Hit coll_hit;
extern s32 game_frame_count;

extern s32 moby_is_dead_or_excluded_pal(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern void sparks_spray_from_target(Moby *, f32, f32);
extern s32 moby_shapes_find_point_by_value(vu0_q, Vars *);
extern s32 sound_play_class_at(s32, s32, Moby *, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern Owner *moby_get_motion_vars_pal(Moby *);
extern s32 coll_sphere_push(vu0_q *, s32, Moby *, f32);
extern s32 timer_tick_short(s16 *);

void charge_homing_update(Moby *moby, Vars *vars, void (*move)(Moby *), s16 time, vu0_q last, s32 free, s32 reached, s32 finished, u8 sparks) STACK_ARGS;

/* True the first time that it is called in a state. */
static __inline__ s32 is_first(Moby *moby) {
    if ((moby->entered ^ 1) & 1) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

/* The square of the distance between two places. */
static __inline__ f32 distance2(const vu0_q *a, const vu0_q *b) {
    vu0_q gap = vu0_sub_xyz(*a, *b);
    vu0_q saved[2];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(gap, gap), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* The place that lies step in front of from. */
static __inline__ void on_by(vu0_q *to, const vu0_q *from, const vu0_q *step) {
    *to = vu0_add_xyz(*from, *step);
}

/* The place that lies k steps behind from. */
static __inline__ void back_by(vu0_q *to, const vu0_q *from, const vu0_q *step, vu0_q k) {
    *to = vu0_sub_xyz(*from, vu0_scale_xyz(*step, k));
}

/* Updates a charge that homes in on its target: move steps it, and it goes to the state reached when it gets there, to free
 * when nothing is around it any more, and to finished when its target is gone, its time is up or something is in the way. */
void charge_homing_update(Moby *moby, Vars *vars, void (*move)(Moby *), s16 time, vu0_q last, s32 free, s32 reached, s32 finished, u8 sparks) {
    if (is_first(moby)) {
        vars->time = (time * 5 + 2) / 6;
        vars->age = 0;
    }
    if (moby_is_dead_or_excluded_pal(vars->target) != 0) {
        vars->target = 0;
        func_00474368(moby, finished, -1);
        return;
    }
    move(moby);
    if (sparks) {
        sparks_spray_from_target(moby, 0.0f, 1.0f);
    }
    if (moby_shapes_find_point_by_value(moby->pos, vars) != 0) {
        moby->pos = last;
        func_00474368(moby, reached, -1);
        sound_play_class_at(0, 0, moby, 0, 0x24F0);
    } else if (game_frame_count % 10 == 0) {
        vu0_q way = vu0_sub_xyz(moby->pos, last);
        vu0_q from, to;

        vu0_normalize(&way);
        back_by(&from, &last, &way, vu0_const_x(0x3E4CCCCD));
        on_by(&to, &moby->pos, &way);
        if (coll_test_line(&from, &to, 1, moby, 0) != 0) {
            s32 near = distance2(&coll_hit.point, &moby->pos) < 0.5f;

            if (coll_hit.moby != 0) {
                Owner *owner = moby_get_motion_vars_pal(coll_hit.moby);

                if (near && vars->target != coll_hit.moby && owner != 0 && owner->moby != 0 && vars->target != owner->moby) {
                    func_00474368(moby, finished, -1);
                }
            } else if (near) {
                func_00474368(moby, finished, -1);
            }
        } else if (coll_sphere_push(&moby->pos, 1, moby, moby->size / moby->class_->scale * 15.0f) == 0) {
            func_00474368(moby, free, -1);
        }
    }
    if (timer_tick_short(&vars->time) != 0) {
        func_00474368(moby, finished, -1);
    }
}
