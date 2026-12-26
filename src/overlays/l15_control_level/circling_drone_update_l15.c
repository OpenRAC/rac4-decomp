/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x50];
    f32 health;
    u8 pad54[0xE0 - 0x54];
    vu0_q goal_position;
    Moby *center_moby;
    u8 padF4[0xF8 - 0xF4];
    s32 group_index;
    f32 speed;
    f32 ring_angle;
    f32 f104;
    u8 pad108[0x110 - 0x108];
    f32 bank_angle;
    f32 bank_angle_goal;
    s32 gap_timer;
    f32 yaw_speed;
    f32 f120;
    f32 f124;
    s32 sound_handle;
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
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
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

extern HitSlot damage_queue[];

extern s32 timer_tick(s32 *);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_wrap_floor(f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_approach_accel(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void moby_resolve_hit_damage(Moby *, f32 *, Hit *);
extern void sound_stop_moby_voices(Moby *, s32);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void ui_player_set_weapon_override_level(void *, s32, s32);
extern void explosion_spawn_full(Moby *, vu0_q, vu0_q *, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, u8, s32);
extern void moby_approach_goal(Moby *);
extern void drone_group_update(Moby *, s32);
extern void drone_group_find_widest_gap(Moby *, s32, f32 *, f32 *);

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
    angle_approach_accel(&moby->rot[2], heading(moby->pos, vars->center_moby->pos), &vars->yaw_speed, 0.0069813174f, 0.0069813174f, 0.418879062f, 0);
}

/* The hit an object took, if any. */
static __inline__ Hit *hit_of(Moby *moby) {
    Hit *hit = 0;

    if (moby->slot != 0xFF && (&damage_queue[0] + moby->slot)->moby == moby) {
        hit = moby_damage_get(moby, -1, 0);
    }
    return hit;
}

/* Takes the object out of play. */
static __inline__ void retire(Moby *moby) {
    moby->collision = 0;
    moby->flags |= 0x41;
    moby->flags &= ~0x1000;
    sound_stop_moby_voices(moby, 1);
    moby_set_state(moby, 7, -1);
}

/* Runs one of the drones that circle an object: it flies to its place in the ring, keeps it or roams, faces the object
 * and blows up when its health is gone. */
void circling_drone_update_l15(Moby *moby) {
    Vars *vars = moby->vars;
    f32 damage;
    f32 direction;
    f32 width;
    Hit *hit;

    moby->scale = moby->class_->scale * 1.5f;
    if (moby->state != 0 && moby->state != 7) {
        ui_player_set_weapon_override_level(moby, 4, -1);
    }
    switch (moby->state) {
    case 0:
        retire(moby);
        return;
    case 1: {
        vu0_q step;
        f32 far;
        f32 speed;

        far = distance(moby->pos, vars->goal_position);
        speed = sqrt_asm(far * 80.0f) * 0.0166666675f;
        vars->speed = speed < vars->speed ? speed : vars->speed;
        step = vu0_resize_copy(vu0_sub_xyz(vars->goal_position, moby->pos), vars->speed);
        moby->pos = vu0_add_xyz(moby->pos, step);
        if (far < 0.05f) {
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    case 2: {
        f32 yaw = heading(vars->center_moby->pos, moby->pos);
        f32 turn = angle_sub(vars->ring_angle, yaw);

        turn = turn > 0.7853982f ? 0.7853982f : turn;
        turn = turn < -0.7853982f ? -0.7853982f : turn;
        flat_direction(&vars->goal_position, angle_add(turn, yaw), 8.0f);
        vars->goal_position = vu0_add_xyz(vars->goal_position, vars->center_moby->pos);
        vars->goal_position = vu0_set_z(vars->goal_position, vu0_lit_x(501.5f));
        moby_approach_goal(moby);
        face(moby, vars);
        if (ground_distance(moby->pos, vars->goal_position) < 2.0f) {
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    case 3:
    case 4:
        drone_group_update(moby, vars->group_index);
        flat_direction(&vars->goal_position, vars->ring_angle, 8.0f);
        vars->goal_position = vu0_add_xyz(vars->goal_position, vars->center_moby->pos);
        vars->goal_position = vu0_set_z(vars->goal_position, vu0_lit_x(501.5f));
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
            vars->gap_timer = 0;
        }
        if (timer_tick(&vars->gap_timer)) {
            f32 yaw;
            f32 z;

            drone_group_find_widest_gap(moby, vars->group_index, &direction, &width);
            width *= rand_range(0.3f, 0.7f);
            yaw = angle_add(direction, angle_wrap_floor(width));
            flat_direction(&vars->goal_position, yaw, rand_range(8.0f, 12.0f));
            vars->goal_position = vu0_add_xyz(vars->goal_position, vars->center_moby->pos);
            z = collision_ground_height(vars->goal_position, 0, 0, 0.5f, 32.0f);
            z += rand_range(2.5f, 5.0f);
            vars->goal_position = vu0_set_z(vars->goal_position, vu0_float_x(z));
            vars->gap_timer = rand_int(45, 90);
        }
        speed = sqrt_asm(distance(moby->pos, vars->goal_position) * 80.0f) * 0.0166666675f;
        math_approach(&vars->speed, speed, 0.0111111114f);
        vars->speed = speed < vars->speed ? speed : vars->speed;
        step = vu0_resize_copy(vu0_sub_xyz(vars->goal_position, moby->pos), vars->speed);
        moby->pos = vu0_add_xyz(moby->pos, step);
        face(moby, vars);
        break;
    }
    case 6:
        break;
    case 7:
        return;
    }
    moby->rot[0] = angle_add(moby->rot[0], vars->bank_angle);
    vars->ring_angle = angle_add(vars->ring_angle, 0.0130899707f);
    math_approach(&vars->bank_angle, vars->bank_angle_goal, 0.0069813174f);
    moby->time++;
    damage = 0.0f;
    hit = hit_of(moby);
    moby_resolve_hit_damage(moby, &damage, hit);
    if (hit != 0 && (hit->from == 0 || hit->from->class_id != moby->class_id) && damage > 0.0f) {
        math_approach(&vars->health, 0.0f, damage);
        if (vars->health == 0.0f) {
            explosion_spawn_full(moby, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0, 0)), NULL, 0.0f, 0.0f, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 10, 3, 16, -1, 1, 1, -1, 0, 0x80801);
            if (vars->sound_handle != -1) {
                sound_stop_handle(vars->sound_handle);
            }
            vars->sound_handle = -1;
            sound_play_moby(0, 0, moby);
            retire(moby);
        }
    }
    moby->slot = 0xFF;
}
