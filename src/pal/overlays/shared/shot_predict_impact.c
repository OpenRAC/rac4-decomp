/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x10];
    s32 value;
} Class;

typedef struct {
    u8 pad00[0x2F14];
    s32 team;
} ShotOwner;

typedef struct {
    vu0_q direction;
    vu0_q impact_normal;
    u8 pad20[0x30 - 0x20];
    ShotOwner *owner;
    s8 impact_time;
    s8 predict_timer;
    u8 pad36[0x3A - 0x36];
    u8 own;
    u8 pad3B;
    f32 speed;
    u8 pad40[0x50 - 0x40];
    vu0_q impact_point;
    u8 pad60[0x80 - 0x60];
    s32 frames;
} ShotVars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *class_data;
    u8 pad28[0x98 - 0x28];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    ShotVars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
};

typedef struct {
    u8 pad00[0x18];
    Moby *moby;
} TraceResult;

extern TraceResult trace_result;
extern vu0_q collision_hit_point;
extern vu0_q coll_normal;

extern s32 coll_test_line(vu0_q *from, vu0_q *to, s32 flags, void *ignored, s32 out);
extern s32 timer_tick_byte(s8 *timer);
extern void func_00474368(Moby *moby, s32 state, s32 type);
extern void player_mobys_restore_collision_except(s32 owner);
extern void player_mobys_clear_collision(void);
extern s32 shot_prediction_passes_moby(Moby *moby);

static __inline__ s32 in_state(Moby *moby, s32 state) {
    return moby->state == state;
}

/* Wakes the object that was hit when it is one that can be. */
static __inline__ void wake(u8 targetable) {
    if (targetable && in_state(trace_result.moby, 3)) {
        func_00474368(trace_result.moby, 4, -1);
    }
}

/* A line test for no owner. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to) {
    s32 hit;
    s32 found;
    Moby *moby;

    player_mobys_restore_collision_except(-1);
    hit = coll_test_line(from, to, 2, 0, 0);
    if (hit != 0) {
        found = 0;
        moby = trace_result.moby;
        if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD &&
            (moby->class_id == 0x186D || moby->class_id == 0x10A9)) {
            found = 1;
        }
        wake(found);
    }
    player_mobys_clear_collision();
    return hit;
}

/* Looks ahead along the flight for the wall that will be hit, through at most four objects that do not count. */
void shot_predict_impact(Moby *moby) {
    Moby *passed[4];
    vu0_q saved[2];
    vu0_q to;
    vu0_q normal;
    vu0_q offset;
    vu0_q length;
    vu0_q *from;
    s32 acc;
    s32 count;
    s32 i;
    ShotVars *vars = moby->pvars;

    if (vars->own) {
        return;
    }
    count = 0;
    if (timer_tick_byte(&vars->predict_timer)) {
        vars->predict_timer = 4;
        to = vu0_add_xyz(moby->position,
                         vu0_scale_xyz(vu0_scale_xyz(vu0_scale_xyz(vars->direction, vu0_load_x(vars->speed)),
                                                     vu0_float_x((f32)((vars->frames * 5 + 2) / 6))),
                                       vu0_lit_x(0.25f)));
        from = &moby->position;
        if (!vars->own) {
            player_mobys_restore_collision_except(vars->owner->team);
        }
    again:
        if ((!vars->own && coll_test_line(from, &to, 2, 0, 0)) || (vars->own && trace(from, &to))) {
            if (count < 4 && shot_prediction_passes_moby(trace_result.moby)) {
                passed[count++] = trace_result.moby;
                trace_result.moby->collision = 0;
                goto again;
            }
            normal = coll_normal;
            vu0_normalize_apart(&normal, &saved[0], &saved[1]);
            vars->impact_normal = normal;
            vars->impact_normal = vu0_set_w(vars->impact_normal, vu0_w_bits(0));
            vars->impact_point = collision_hit_point;
            offset = vu0_sub_xyz(moby->position, vars->impact_point);
            offset = vu0_mul(offset, offset);
            length = vu0_sqrt(vu0_sum_acc(offset, vu0_ones(), acc), saved);
            vars->impact_time = (s32)(vu0_read_x(length) / vars->speed);
        }
        if (!vars->own) {
            player_mobys_clear_collision();
        }
    }
    for (i = 0; i < count; i++) {
        passed[i]->collision = passed[i]->class_data->value;
    }
}
