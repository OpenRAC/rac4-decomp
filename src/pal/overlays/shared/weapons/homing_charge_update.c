/* cflags: -mvu0-use-vf0-vf3 @divpad -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    vu0_q velocity;
    vu0_q target;
    vu0_q last_position;
    f32 f30;
    f32 damage;
    u32 last_trace_time;
    s16 timer;
    u8 stuck;
    u8 pad3F;
    Moby *stuck_to;
} HomingChargeVars;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Model;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Model *class_data;
    u8 pad28[0x70 - 0x28];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    HomingChargeVars *pvars;
    u8 padB0[8];
    void *parent;
    s16 class_id;
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    f32 rotation[3];
};

typedef struct {
    u8 pad0[0x18];
    Moby *f18;
} Hit;

typedef struct {
    u8 pad0[0x5C];
    u8 *f5C;
} Sprites;

extern Hit trace_result;
extern vu0_q collision_hit_point;
extern Sprites particle_texture_table;
extern s32 game_frame_count;
extern s32 D_L00_00222390[2];
extern s32 timer_tick_short(s16 *);
extern void exhaust_spark_burst_spawn(Moby *);
extern void moby_delete_pal(Moby *);
typedef struct { vu0_q q; } Vec;
extern void vector_spring_toward(vu0_q, vu0_q *, vu0_q, f32 *, vu0_q, s32, f32, f32, f32, f32);
extern f32 math_atan2_pal(f32, f32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void func_00474368(Moby *, s32, s32);
extern s32 sound_play_class_on_moby_pal(s32, s32, Moby *, s32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern s32 rand_int_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 math_ease_cosine(f32);
extern s32 color_mix_pal(s32, s32, f32);
extern void moby_set_rgb_packed(Moby *, s32);
extern f32 lerp_float_pal(f32, f32, f32);
extern void moby_damage_sphere(Moby *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern s32 moby_is_dead_or_excluded_pal(Moby *);

static __inline__ s32 first_frame(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

static __inline__ f32 distance_squared(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q delta = vu0_sub_xyz(a, b);
    vu0_q sum = vu0_dot_xyz(delta, delta);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ s32 is_kind(Moby *o) {
    s32 r = 0;

    if (o != 0 && o->state != 0xFE && o->state != 0xFD && (o->class_id == 0x186D || o->class_id == 0x10A9)) {
        r = 1;
    }
    return r;
}

static __inline__ s32 is_open(Moby *o) {
    return o->state == 3;
}

static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 mask, void *skip, void *damage) {
    s32 found;

    player_mobys_restore_collision_except(-1);
    found = coll_test_line(from, to, mask, skip, damage);
    if (found) {
        u8 kind = is_kind(trace_result.f18);

        if (kind && is_open(trace_result.f18)) {
            func_00474368(trace_result.f18, 4, -1);
        }
    }
    player_mobys_clear_collision();
    return found;
}

static __inline__ void burst(Moby *moby) {
    exhaust_spark_burst_spawn(moby);
    sound_play_class_on_moby_pal(0x12, 0, moby, 0x2570);
    moby_delete_pal(moby);
}

static __inline__ void add_to(vu0_q *sum, vu0_q v) {
    *sum = vu0_add_xyz(*sum, v);
}

static __inline__ void copy(vu0_q *to, const vu0_q *from) {
    *to = *from;
}

static __inline__ f32 share(f32 a, f32 b) {
    return a / b;
}

/* Moves a homing charge: it steers to its target and looks for a hit now and then, and once it is stuck it swells, reddens and goes off. */
void homing_charge_update(Moby *moby) {
    HomingChargeVars *vars = moby->pvars;

    switch (moby->state) {
    case 0: {
        vu0_q drift, start;
        f32 wait;

        if (first_frame(moby)) {
            vars->timer = 250;
        }
        if (timer_tick_short(&vars->timer)) {
            exhaust_spark_burst_spawn(moby);
            moby_delete_pal(moby);
            return;
        }
        vector_spring_toward(moby->position, &vars->velocity, vars->target, &vars->f30, vu0_zero_q_apart(), 0, 0.028800001f, 0.43200004f, 0.25132743f, 5.0f);
        moby->rotation[1] = -math_atan2_pal(length_xy(vars->velocity), vu0_lane_z(vars->velocity));
        moby->rotation[2] = math_atan2_pal(vec_x(vars->velocity), vec_y(vars->velocity));
        add_to(&moby->position, vars->velocity);
        wait = (s32)(distance_squared(moby->position, vars->target) * 0.35f) + 1;
        wait = wait < 15.0f ? wait : 15.0f;
        wait = wait > 2.0f ? wait : 2.0f;
        if (game_frame_count > vars->last_trace_time + wait) {
            if (trace(&vars->last_position, &moby->position, 2, moby->parent, 0)) {
                Moby *other;

                sound_play_class_on_moby_pal(0x13, 0, moby, 0x2570);
                other = trace_result.f18;
                if (other != 0 && other->state != 0xFE && other->state != 0xFD && (other->class_id == 0x10A9 || other->class_id == 0x263B)) {
                    vars->stuck_to = other;
                    vars->stuck = 1;
                }
                moby->position = collision_hit_point;
                func_00474368(moby, 1, -1);
            }
            copy(&vars->last_position, &moby->position);
            vars->last_trace_time = game_frame_count;
        }
        if ((game_frame_count & 1) == (((s32)moby >> 8) & 1)) {
            u8 *spark;

            vector_random_speed_pal(&drift, 0.05f, 0.075f);
            start = vu0_add_xyz(vu0_scale_xyz(drift, vu0_const_x(0x41200000)), moby->position);
            spark = func_L00_0061AB40(&start, (vu0_q *)D_L00_00222390, (rand_int_pal(10, 30) * 5 + 2) / 6, 0x102080, rand_int_pal(-1, -3), 0x70, 0, 0, 105000.0f, 210000.0f, 0.0024f);
            if (spark != 0) {
                spark[3] = rand_below_pal(2) ? 0x48 : 0x44;
                spark[2] = *particle_texture_table.f5C;
            }
        }
        break;
    }
    case 1: {
        f32 t;

        if (first_frame(moby)) {
            vars->timer = 37;
        }
        t = share(vars->timer, 37.0f);
        t = math_ease_cosine(t);
        moby_set_rgb_packed(moby, color_mix_pal(0x800000FF, 0x80103080, t));
        moby->scale = moby->class_data->f24 * lerp_float_pal(6.0f, 5.0f, t);
        if (timer_tick_short(&vars->timer) && vars->stuck == 0) {
            moby_damage_sphere(moby, vu0_add_xyz(moby->position, vu0_scale_xyz(moby->basis[0], vu0_const_x(0xBF000000))), 1, 0, 0.75f, vars->damage, 1.0f, 1, 0);
            burst(moby);
        }
        if (vars->stuck != 0 && (moby_is_dead_or_excluded_pal(vars->stuck_to) || vars->stuck_to->class_id != 0x10A9 || vars->stuck_to->state == 5)) {
            burst(moby);
        }
        break;
    }
    }
}
