/* cflags: -ffast-math @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef int PalEffectQuad __attribute__((mode(TI)));

typedef struct Moby Moby;

typedef struct {
    f32 damage;
    Moby *target;
    s16 life;
    u8 padA[2];
    s32 bounce_sound_timer;
    vu0_q velocity;
} BouncingShotVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x49];
    u16 age;
    u8 pad6C[0x40];
    BouncingShotVars *vars;
    u8 padB0[8];
    s32 owner;
    u8 padBC[2];
    u8 fBE;
    u8 padBF[0x35];
    f32 pitch;
    f32 yaw;
};

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[0x24];
    vu0_q normal;
} Hit;

extern s32 D_L00_00222390[2];
extern f32 death_height[1];
extern s32 D_00223220[2];
extern Hit trace_result;
extern s32 game_frame_count;
s32 D_L01_0022122C = 0;

extern s32 explosion_spawn(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);
extern void bouncing_shot_damage_at_point(Moby *, vu0_q, f32, f32);
extern Moby *bouncing_shot_find_target(Moby *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 coll_sphere_push(vu0_q *, s32, void *, f32);
extern s32 timer_tick_pal(s32 *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern void moby_delete_pal(Moby *);
extern s32 moby_is_dead_or_excluded_pal(void *);
extern void func_00474368(Moby *, s32, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern vu0_q vector_level_from_angle(void *, f32, f32);

/* The square of the distance on the ground from an object to its target; 100 without a target. */
static __inline__ f32 reach(Moby *target, Moby *moby) {
    if (target) {
        vu0_q saved[1];
        vu0_q sum = vu0_sum_xy(vu0_square(vu0_sub_xyz(moby->position, target->position)));

        saved[0] = sum;
        return vu0_read_x(sum);
    }
    return 100.0f;
}

/* The length of the part of v on the ground. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* 1 when the shot has fallen too low or has lived too long. */
static __inline__ s32 is_over(Moby *moby, BouncingShotVars *vars) {
    s32 over = 0;

    moby->age++;
    vars->life--;
    if (vu0_lane_z(moby->position) < death_height[0] || vars->life < -150) {
        over = 1;
    }
    return over;
}

static __inline__ void add2(vu0_q *to, const vu0_q *a, const vu0_q *b) {
    *to = vu0_add_xyz(*a, *b);
}
static __inline__ void fall(vu0_q *v) {
    *v = vu0_add_z(*v, vu0_const_x(0xBC03126F));
}
static __inline__ void bounce2(vu0_q *v, vu0_q normal) {
    f32 d = dot(normal, *v) * 1.9f;
    *v = vu0_sub_xyz(*v, vu0_scale_xyz(normal, vu0_float_x(d)));
}
static __inline__ void set(vu0_q *to, vu0_q v) {
    *to = v;
}
/* 1 the first time it is called in a state. */
static __inline__ s32 first_time(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ void blast(Moby *moby, Moby *burst) {
    if (burst) {
        burst->owner = moby->owner;
    }
}

/* Update of a bouncing shot: it falls, turns with its speed, jumps off what it hits toward the nearest target and
 * bursts near one, on a hit object, or at the end of its time. */
void bouncing_shot_update(Moby *moby) {
    BouncingShotVars *vars = moby->vars;
    vu0_q from;
    vu0_q to;
    vu0_q normal;

    if (moby->state != 2) {
        if ((u8)is_over(moby, vars)) {
            func_00474368(moby, 2, -1);
        }
        timer_tick_pal(&vars->bounce_sound_timer);
    }
    switch (moby->state) {
        case 0:
            func_00474368(moby, 1, -1);
        case 1: {
            f32 before = reach(vars->target, moby);
            f32 speed, now;
            s32 kind;
            f32 limit;

            moby->position = vu0_sub_z(moby->position, vu0_const_x(0x3E4CCCCD));
            from = moby->position;
            add2(&to, &from, &vars->velocity);
            fall(&vars->velocity);
            speed = length_xy(vars->velocity);
            limit = 0.20000002f;
            speed = speed > limit ? limit : speed;
            speed = speed > 0.0f ? speed : 0.0f;
            kind = 0;
            moby->yaw = math_atan2_pal(vec_x(vars->velocity), vec_y(vars->velocity));
            moby->pitch = angle_add_pal(moby->pitch, speed * 0.25132743f / limit);
            if (moby->age <= 24) {
                kind |= 2;
            }
            now = reach(vars->target, moby);
            if (before < now || now < 6.25f) {
                func_00474368(moby, 2, -1);
            } else if ((game_frame_count & 3) == (((s32)moby >> 8) & 3) && moby->age > 25) {
                if (coll_sphere_push(&moby->position, 1, moby, 1.0f) && trace_result.moby) {
                    func_00474368(moby, 2, -1);
                }
            }
            if (coll_test_line(&from, &to, kind, moby, 0)) {
                Hit *hit = &trace_result;

                if (hit->moby) {
                    func_00474368(moby, 2, -1);
                }
                if (vars->life <= 0) {
                    func_00474368(moby, 2, -1);
                }
                set(&normal, hit->normal);
                vu0_normalize(&normal);
                bounce2(&vars->velocity, normal);
                if (moby_is_dead_or_excluded_pal(vars->target)) {
                    vars->target = bouncing_shot_find_target(moby);
                }
                if (vars->target) {
                    f32 angle = math_atan2_pal(vec_x(vars->target->position) - vec_x(moby->position), vec_y(vars->target->position) - vec_y(moby->position));
                    f32 z = *((f32 *)&vars->velocity + 2);

                    vars->velocity = vector_level_from_angle(D_00223220, speed, angle);
                    vars->velocity = vu0_set_z(vars->velocity, vu0_float_x(z));
                }
                if (vars->bounce_sound_timer == 0) {
                    sound_play_moby_pal(0, 0, moby);
                    vars->bounce_sound_timer = 10;
                }
            } else {
                moby->position = to;
            }
            moby->position = vu0_add_z(moby->position, vu0_const_x(0x3E4CCCCD));
            break;
        }
        case 2:
            if (first_time(moby)) {
    sound_play_moby_pal(1, 0, moby);
{ Moby *burst = (Moby *)explosion_spawn(moby->position, 0, 10, 10, 10, 10, 10, 1, 0.35f, 0.0f, 0.0f, 2.0f,
        0, 0, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
        0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(PalEffectQuad *)&D_L00_00222390);
    bouncing_shot_damage_at_point(moby, moby->position, 2.5f, vars->damage);
blast(moby, burst);
    D_L01_0022122C--;
}
            } else {
                moby_delete_pal(moby);
            }
            break;
    }
}
