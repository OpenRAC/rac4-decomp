/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} Form;

typedef struct {
    u8 pad0[0x2F14];
    s32 team;
} ShotOwner;

typedef struct {
    vu0_q direction;
    vu0_q impact_normal;
    u8 pad20[0x30 - 0x20];
    ShotOwner *owner;
    s8 impact_time;
    u8 predict_timer;
    u8 pad36[4];
    u8 f3A;
    u8 pad3B;
    f32 speed;
    u8 pad40[0x50 - 0x40];
    vu0_q impact_point;
    u8 pad60[0x80 - 0x60];
    s32 f80;
} ShotVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Form *class_data;
    u8 pad28[0x98 - 0x28];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    ShotVars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
} Moby;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
} TraceResult;

extern TraceResult trace_result;
extern vu0_q collision_hit_point;
extern vu0_q coll_normal;

extern s32 timer_tick_byte(void *);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void moby_set_state(Moby *, s32, s32);
extern s32 shot_prediction_passes_moby(Moby *);

/* The distance from a to b. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), acc), saved));
}

/* Whether the object is alive and one of the two pods. */
static __inline__ s32 is_pod(Moby *m) {
    s32 r = 0;

    if (m != 0 && m->state != 0xFE && m->state != 0xFD && (m->class_id == 0x186D || m->class_id == 0x10A9)) {
        r = 1;
    }
    return (u8)r;
}

/* Whether the object is in this state. */
static __inline__ s32 in_state(Moby *m, u8 state) {
    return m->state == state;
}

/* Traces a line against everything; a pod in its third state that is hit goes to its fourth. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 flags, void *skip, s32 damage) {
    s32 hit;

    player_mobys_restore_collision_except(-1);
    hit = coll_test_line(from, to, flags, skip, damage);
    if (hit) {
        if (is_pod(trace_result.moby) && in_state(trace_result.moby, 3)) {
            moby_set_state(trace_result.moby, 4, -1);
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* Works out every few frames where the shot will land: the surface's place, its direction and the time to it. Objects
 * that it passes through are taken out of the collision for the search. */
void shot_predict_impact(Moby *moby) {
    Moby *passed[4];
    ShotVars *vars = moby->pvars;
    s32 count, i;

    if (vars->f3A != 0) {
        return;
    }
    count = 0;
    if (timer_tick_byte(&vars->predict_timer)) {
        vu0_q end;

        vars->predict_timer = 5;
        end = vu0_add_xyz(moby->position, vu0_scale_xyz(vu0_scale_xyz(vu0_scale_xyz(vars->direction, vu0_load_x(vars->speed)), vu0_float_x(vars->f80)), vu0_lit_x(0.2f)));
        if (vars->f3A == 0) {
            player_mobys_restore_collision_except(vars->owner->team);
        }
    again:
        if ((vars->f3A == 0 && coll_test_line(&moby->position, &end, 2, 0, 0)) ||
            (vars->f3A != 0 && trace(&moby->position, &end, 2, 0, 0))) {
            vu0_q normal;

            if (count < 4 && shot_prediction_passes_moby(trace_result.moby)) {
                passed[count++] = trace_result.moby;
                trace_result.moby->collision = 0;
                goto again;
            }
            normal = coll_normal;
            vu0_normalize(&normal);
            vars->impact_normal = normal;
            vars->impact_normal = vu0_set_w(vars->impact_normal, vu0_w_bits(0));
            vars->impact_point = collision_hit_point;
            vars->impact_time = distance(moby->position, vars->impact_point) / vars->speed;
        }
        if (vars->f3A == 0) {
            player_mobys_clear_collision();
        }
    }
    for (i = 0; i < count; i++) {
        passed[i]->collision = passed[i]->class_data->collision;
    }
}
