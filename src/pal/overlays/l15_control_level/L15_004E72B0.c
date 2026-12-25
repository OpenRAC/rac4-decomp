/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} Class;

typedef struct {
    u8 pad0[0x50];
    f32 health;
    u8 pad54[0xE0 - 0x54];
    vu0_q goal;
    Moby *target;
    u8 padF4[4];
    s32 group;
    f32 speed;
    f32 angle;
    f32 f104;
    u8 pad108[8];
    f32 f110;
    f32 f114;
    s32 timer;
    f32 turn;
    f32 f120;
    f32 f124;
    s32 sound;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[3];
    Class *class_;
    u8 pad28[4];
    u8 hit;
    u8 pad2D[7];
    u16 flags;
    u8 pad36[0x34];
    u16 time;
    u8 pad6C[4];
    f32 scale;
    u8 pad74[0x24];
    s32 f98;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[0xC];
    s16 class_id;
    u8 fBE;
    u8 padBF[0x31];
    f32 rot[3];
};

typedef struct {
    u8 pad0[0x20];
    Moby *source;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} HitSlot;

extern HitSlot D_002424C0[];

extern s32 func_00453CE8(s32 *);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00454370(f32, f32);
extern f32 func_004543B8(f32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern f32 func_00476080(f32 *, f32, f32);
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern f32 func_004767E0(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void func_00483248(Moby *, f32 *, Hit *);
extern void func_004E29B8(Moby *, s32);
extern void sound_stop_handle(s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void func_L00_006215A0__pal(Moby *, s32, s32);
extern void explosion_spawn_full(Moby *, vu0_q, vu0_q *, f32, f32, s32, s32, s32, s32, s32, s32, s32, u8, s32, f32, f32, f32, f32, f32);
extern void moby_approach_goal(Moby *);
extern void func_L15_004E81A8(Moby *, s32);
extern void func_L15_004E8CC0(Moby *, s32, f32 *, f32 *);

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones()), saved));
}

/* The distance between two points on the ground. */
static __inline__ f32 ground_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* The direction from one point to another on the ground. */
static __inline__ f32 heading(vu0_q from, vu0_q to) {
    return func_00454208(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* The vector of a length at an angle on the ground. */
static __inline__ vu0_q at_angle(f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;
    f32 x, y;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    x = pair[0] * length;
    y = pair[1] * length;
    return vu0_join(vu0_quad_floats(y, x), vu0_pair_const_q(0, 0));
}

/* A number kept between -limit and limit. */
static __inline__ f32 within(f32 x, f32 limit) {
    x = x > limit ? limit : x;
    return x < -limit ? -limit : x;
}

/* Whether a state has just begun; marks it as begun. */
static __inline__ s32 begins(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Hides the object and puts it to rest. */
static __inline__ void hide(Moby *moby) {
    moby->flags |= 0x41;
    moby->flags &= ~0x1000;
    moby->f98 = 0;
    func_004E29B8(moby, 1);
    func_00474368(moby, 7, -1);
}

/* The last hit on an object, if it was the one hit. */
static __inline__ Hit *hit_of(Moby *moby) {
    Hit *hit = 0;

    if (moby->hit != 0xFF && (&D_002424C0[moby->hit])->moby == moby) {
        hit = moby_damage_get(moby, -1, 0);
    }
    return hit;
}

/* Moves the object towards its goal; the speed never passes the distance. */
static __inline__ void step_to_goal(Moby *moby, Vars *vars) {
    vu0_q step = vu0_resize_copy(vu0_sub_xyz(vars->goal, moby->pos), vars->speed);

    moby->pos = vu0_add_xyz(moby->pos, step);
}

/* Puts the goal beside the target, at an angle and a distance. */
static __inline__ void goal_at(Vars *vars, f32 angle, f32 length) {
    vu0_q at = at_angle(angle, length);

    vars->goal = vu0_set_xyz(vars->goal, at);
    vars->goal = vu0_add_xyz(vars->goal, vars->target->pos);
}

/* Turns the object to its target. */
static __inline__ void face_target(Moby *moby, Vars *vars) {
    func_004767E0(&moby->rot[2], heading(moby->pos, vars->target->pos), &vars->turn, 0.010053097f, 0.010053097f, 0.50265485f, 0);
}

/* Runs a flying object that circles its target. */
void func_L15_004E72B0(Moby *moby) {
    Vars *vars = moby->vars;
    f32 damage;
    Hit *hit;

    moby->scale = moby->class_->scale * 1.5f;
    if (moby->state != 0 && moby->state != 7) {
        func_L00_006215A0__pal(moby, 4, -1);
    }
    switch (moby->state) {
    case 0:
        hide(moby);
        return;
    case 1: {
        f32 far = distance(moby->pos, vars->goal);
        f32 speed = sqrt_asm(far * 80.0f) * 0.020000001f;

        vars->speed = speed < vars->speed ? speed : vars->speed;
        step_to_goal(moby, vars);
        if (far < 0.05f) {
            func_00474368(moby, 2, -1);
        }
        break;
    }
    case 2: {
        f32 away = heading(vars->target->pos, moby->pos);

        goal_at(vars, func_00454328(within(func_00454370(vars->angle, away), 0.7853982f), away), 8.0f);
        vars->goal = vu0_set_z(vars->goal, vu0_const_x(0x43FAC000));
        moby_approach_goal(moby);
        face_target(moby, vars);
        if (ground_distance(moby->pos, vars->goal) < 2.0f) {
            func_00474368(moby, 3, -1);
        }
        break;
    }
    case 3:
    case 4:
        func_L15_004E81A8(moby, vars->group);
        goal_at(vars, vars->angle, 8.0f);
        vars->goal = vu0_set_z(vars->goal, vu0_const_x(0x43FAC000));
        moby_approach_goal(moby);
        face_target(moby, vars);
        if (moby->state == 4 && moby->time >= 5) {
            math_approach_accel(&vars->f104, &vars->f124, vars->f120, 0.0025132743f, 0.0025132743f, 0.015707964f);
            if (vars->f104 == vars->f120) {
                func_00474368(moby, 3, -1);
            }
        }
        break;
    case 5: {
        f32 speed;

        if (begins(moby)) {
            vars->timer = 0;
        }
        if (func_00453CE8(&vars->timer)) {
            f32 angle, spread, way, length, z;

            func_L15_004E8CC0(moby, vars->group, &angle, &spread);
            spread *= func_00472EB8(0.3f, 0.7f);
            way = func_00454328(angle, func_004543B8(spread));
            length = func_00472EB8(8.0f, 12.0f);
            goal_at(vars, way, length);
            z = collision_ground_height(vars->goal, 0, 0, 0.5f, 32.0f);
            z += func_00472EB8(2.5f, 5.0f);
            vars->goal = vu0_set_z(vars->goal, vu0_float_x(z));
            vars->timer = (func_00472E70(45, 90) * 5 + 2) / 6;
        }
        speed = sqrt_asm(distance(moby->pos, vars->goal) * 80.0f) * 0.020000001f;
        func_00476080(&vars->speed, speed, 0.016f);
        vars->speed = speed < vars->speed ? speed : vars->speed;
        step_to_goal(moby, vars);
        face_target(moby, vars);
        break;
    }
    case 6:
        break;
    case 7:
        return;
    }
    moby->rot[0] = func_00454328(moby->rot[0], vars->f110);
    vars->angle = func_00454328(vars->angle, 0.015707964f);
    func_00476080(&vars->f110, vars->f114, 0.010053097f);
    moby->time++;
    damage = 0.0f;
    hit = hit_of(moby);
    func_00483248(moby, &damage, hit);
    if (hit != 0 && (hit->source == 0 || hit->source->class_id != moby->class_id) && damage > 0.0f) {
        func_00476080(&vars->health, 0.0f, damage);
        if (vars->health == 0.0f) {
            explosion_spawn_full(moby, vu0_join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0, 0)), 0, 0.0f, 0.0f, 10, 3, 16, -1, 1, 1, -1, 0, 0x80801, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f);
            if (vars->sound != -1) {
                sound_stop_handle(vars->sound);
            }
            vars->sound = -1;
            func_004E2EF0(0, 0, moby);
            hide(moby);
        }
    }
    moby->hit = 0xFF;
}
