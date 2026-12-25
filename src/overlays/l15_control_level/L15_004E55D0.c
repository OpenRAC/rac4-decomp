/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x50];
    f32 f50;
    u8 pad54[0xE0 - 0x54];
    vu0_q fE0;
    Moby *fF0;
    u8 padF4[0xF8 - 0xF4];
    s32 fF8;
    f32 fFC;
    f32 f100;
    f32 f104;
    u8 pad108[0x110 - 0x108];
    f32 f110;
    f32 f114;
    s32 f118;
    f32 f11C;
    f32 f120;
    f32 f124;
    s32 f128;
} Vars;

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} Class;

struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[3];
    Class *class_;
    u8 pad28[4];
    u8 slot;
    u8 pad2D[0x34 - 0x2D];
    u16 flags;
    u8 pad36[0x6A - 0x36];
    u16 time;
    u8 pad6C[4];
    f32 scale;
    u8 pad74[0x98 - 0x74];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    u8 fBE;
    u8 padBF[0xF0 - 0xBF];
    f32 rot[3];
};

typedef struct {
    u8 pad00[0x20];
    Moby *from;
} Hit;

typedef struct {
    u8 pad00[0x3C];
    Moby *moby;
} HitSlot;

extern HitSlot D_0023EEC0[];

extern s32 timer_tick(s32 *);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 func_00453BA0(f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_approach_accel(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void moby_resolve_hit_damage(Moby *, f32 *, Hit *);
extern void func_004E1A58(Moby *, s32);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void func_L00_0061E468(void *, s32, s32);
extern void explosion_spawn_full(Moby *, vu0_q, vu0_q *, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, u8, s32);
extern void moby_approach_goal(Moby *);
extern void func_L15_004E64B0(Moby *, s32);
extern void func_L15_004E6FC8(Moby *, s32, f32 *, f32 *);

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones()), saved);

    return vu0_read_x(root);
}

/* The distance between two points on the ground. */
static __inline__ f32 ground_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* The direction from one point to another on the ground. */
static __inline__ f32 heading(vu0_q from, vu0_q to) {
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* A vector of a length on the ground in a direction. */
static __inline__ void flat_direction(vu0_q *v, f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    *v = vu0_set_xyz(*v, vu0_pack(vu0_pair_floats(pair[1] * length, pair[0] * length), vu0_pair_const(0, 0)));
}

/* Whether a state has just begun; marks it as begun. */
static __inline__ s32 begins(Moby *moby) {
    s32 first = !(moby->fBE & 1);

    if (first) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Turns the object smoothly towards the one it circles. */
static __inline__ void face(Moby *moby, Vars *vars) {
    angle_approach_accel(&moby->rot[2], heading(moby->pos, vars->fF0->pos), &vars->f11C, 0.0069813174f, 0.0069813174f, 0.418879062f, 0);
}

/* The hit an object took, if any. */
static __inline__ Hit *hit_of(Moby *moby) {
    Hit *hit = 0;

    if (moby->slot != 0xFF && (&D_0023EEC0[0] + moby->slot)->moby == moby) {
        hit = moby_damage_get(moby, -1, 0);
    }
    return hit;
}

/* Takes the object out of play. */
static __inline__ void retire(Moby *moby) {
    moby->f98 = 0;
    moby->flags |= 0x41;
    moby->flags &= ~0x1000;
    func_004E1A58(moby, 1);
    moby_set_state(moby, 7, -1);
}

/* Runs one of the drones that circle an object: it flies to its place in the ring, keeps it or roams, faces the object
 * and blows up when its health is gone. */
void func_L15_004E55D0(Moby *moby) {
    Vars *vars = moby->vars;
    f32 damage;
    f32 direction;
    f32 width;
    Hit *hit;

    moby->scale = moby->class_->scale * 1.5f;
    if (moby->state != 0 && moby->state != 7) {
        func_L00_0061E468(moby, 4, -1);
    }
    switch (moby->state) {
    case 0:
        retire(moby);
        return;
    case 1: {
        vu0_q step;
        f32 far;
        f32 speed;

        far = distance(moby->pos, vars->fE0);
        speed = sqrt_asm(far * 80.0f) * 0.0166666675f;
        vars->fFC = speed < vars->fFC ? speed : vars->fFC;
        step = vu0_resize_copy(vu0_sub_xyz(vars->fE0, moby->pos), vars->fFC);
        moby->pos = vu0_add_xyz(moby->pos, step);
        if (far < 0.05f) {
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    case 2: {
        f32 yaw = heading(vars->fF0->pos, moby->pos);
        f32 turn = angle_sub(vars->f100, yaw);

        turn = turn > 0.7853982f ? 0.7853982f : turn;
        turn = turn < -0.7853982f ? -0.7853982f : turn;
        flat_direction(&vars->fE0, angle_add(turn, yaw), 8.0f);
        vars->fE0 = vu0_add_xyz(vars->fE0, vars->fF0->pos);
        vars->fE0 = vu0_set_z(vars->fE0, vu0_lit_x(501.5f));
        moby_approach_goal(moby);
        face(moby, vars);
        if (ground_distance(moby->pos, vars->fE0) < 2.0f) {
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    case 3:
    case 4:
        func_L15_004E64B0(moby, vars->fF8);
        flat_direction(&vars->fE0, vars->f100, 8.0f);
        vars->fE0 = vu0_add_xyz(vars->fE0, vars->fF0->pos);
        vars->fE0 = vu0_set_z(vars->fE0, vu0_lit_x(501.5f));
        moby_approach_goal(moby);
        face(moby, vars);
        if (moby->state == 4 && moby->time >= 6) {
            math_approach_accel(&vars->f104, &vars->f124, vars->f120, 0.0017453294f, 0.0017453294f, 0.0130899707f);
            if (vars->f104 == vars->f120) {
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 5: {
        vu0_q step;
        f32 speed;

        if (begins(moby)) {
            vars->f118 = 0;
        }
        if (timer_tick(&vars->f118)) {
            f32 yaw;
            f32 z;

            func_L15_004E6FC8(moby, vars->fF8, &direction, &width);
            width *= rand_range(0.3f, 0.7f);
            yaw = angle_add(direction, func_00453BA0(width));
            flat_direction(&vars->fE0, yaw, rand_range(8.0f, 12.0f));
            vars->fE0 = vu0_add_xyz(vars->fE0, vars->fF0->pos);
            z = collision_ground_height(vars->fE0, 0, 0, 0.5f, 32.0f);
            z += rand_range(2.5f, 5.0f);
            vars->fE0 = vu0_set_z(vars->fE0, vu0_float_x(z));
            vars->f118 = rand_int(45, 90);
        }
        speed = sqrt_asm(distance(moby->pos, vars->fE0) * 80.0f) * 0.0166666675f;
        math_approach(&vars->fFC, speed, 0.0111111114f);
        vars->fFC = speed < vars->fFC ? speed : vars->fFC;
        step = vu0_resize_copy(vu0_sub_xyz(vars->fE0, moby->pos), vars->fFC);
        moby->pos = vu0_add_xyz(moby->pos, step);
        face(moby, vars);
        break;
    }
    case 6:
        break;
    case 7:
        return;
    }
    moby->rot[0] = angle_add(moby->rot[0], vars->f110);
    vars->f100 = angle_add(vars->f100, 0.0130899707f);
    math_approach(&vars->f110, vars->f114, 0.0069813174f);
    moby->time++;
    damage = 0.0f;
    hit = hit_of(moby);
    moby_resolve_hit_damage(moby, &damage, hit);
    if (hit != 0 && (hit->from == 0 || hit->from->fBC != moby->fBC) && damage > 0.0f) {
        math_approach(&vars->f50, 0.0f, damage);
        if (vars->f50 == 0.0f) {
            explosion_spawn_full(moby, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0, 0)), NULL, 0.0f, 0.0f, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 10, 3, 16, -1, 1, 1, -1, 0, 0x80801);
            if (vars->f128 != -1) {
                sound_stop_handle(vars->f128);
            }
            vars->f128 = -1;
            sound_play_moby(0, 0, moby);
            retire(moby);
        }
    }
    moby->slot = 0xFF;
}
