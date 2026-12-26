/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct FlyerLeaderVars FlyerLeaderVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x69 - 0x21];
    u8 state_type;
    u16 state_frames;
    u8 pad6C[0xAC - 0x6C];
    FlyerLeaderVars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 fBE;
    u8 padBF;
    vu0_q fC0;
    u8 padD0[0xF0 - 0xD0];
    vu0_q fF0;
} Moby;

struct FlyerLeaderVars {
    u8 pad000[0xD0];
    vu0_q aim_position;
    Moby *target;
    u8 pad0E4[0xF4 - 0xE4];
    s32 target_index;
    u8 pad0F8[0x120 - 0xF8];
    Moby *targets[44];
    u8 pad1D0[3];
    u8 f1D3;
    u8 pad1D4[0x230 - 0x1D4];
    vu0_q place;
    s32 follower_count;
    Moby *first_follower;
    f32 follow_speed;
    f32 turn_speed;
    f32 max_speed;
    u8 pad254[8];
    f32 f25C;
    f32 speed;
    u8 pad264[8];
    s16 sound;
    u8 pad26E[0x2A4 - 0x26E];
    Moby *next;
    u8 pad2A8[4];
    s32 f2AC;
    u8 pad2B0[0x10];
    vu0_q f2C0;
};

typedef struct {
    u8 pad00[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *owner_moby;
} SoundInstance;

extern s32 flyer_leader_init(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern s32 flyer_leader_update_followers(Moby *);
extern void sound_stop_handle(s32);
extern void flyer_links_clear(Moby *);
extern void flyer_wander_update(Moby *);
extern void moby_steer_to_point(Moby *, f32, f32, vu0_q);
extern f32 math_cos(f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern void flyer_link_nearby(Moby *, Moby *);
extern SoundInstance *sound_from_handle(s16);
extern s32 sound_play_class_on_moby(s32, s32, Moby *, s32);
extern void spawn_effect_class_dispatch(void *, Moby *, vu0_q *, vu0_q *, s32, s32, s32);
extern void flyer_leader_gather_followers(Moby *);
extern void flyer_leader_tick_age(Moby *);

extern s32 D_00222920;

/* The object that is aimed at. */
static __inline__ Moby *aim_of(FlyerLeaderVars *vars) {
    Moby *aim = vars->target;

    if (aim == 0 && vars->target_index >= 0)
        aim = vars->targets[vars->target_index];
    return aim;
}

/* 1 the first time it is asked in a state. */
static __inline__ s32 state_begins(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Whether the object's sound is still heard. */
static __inline__ s32 is_heard(Moby *moby, s16 id) {
    s32 heard = 0;
    SoundInstance *sound = sound_from_handle(id);

    if (sound != 0 && moby == sound->owner_moby)
        heard = sound->f10 != 0;
    return heard;
}

/* Stops the object's sound. */
static __inline__ void stop_sound(Moby *moby, FlyerLeaderVars *vars) {
    sound_stop_handle(vars->sound);
    vars->sound = -1;
    flyer_links_clear(moby);
}

/* The square of a length on the ground plane. */
static __inline__ f32 length_squared_xy(vu0_q v) {
    vu0_q saved[1], sum;

    sum = vu0_sum_xy(vu0_square(v));
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Whether the object is near its place, on the ground plane. */
static __inline__ s32 is_near(Moby *moby, FlyerLeaderVars *vars) {
    return length_squared_xy(vu0_sub_xyz(moby->position, vars->place)) < vars->speed * vars->speed;
}

/* The dot product of two directions. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1], sum;
    s32 acc;

    sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The sum of the products of two directions, in the first lane. */
static __inline__ vu0_q dot_sum(vu0_q a, vu0_q b) {
    vu0_q saved[1], sum;
    s32 acc;

    sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    saved[0] = sum;
    return sum;
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* A direction made of three numbers. */
static __inline__ vu0_q row_of(f32 x, f32 y, f32 z) {
    vu0_q xy = vu0_quad_floats(x, y);

    return vu0_join(xy, vu0_z_and_zero(z));
}

/* The z of a vector: vec_z with its scratch register named. */
static __inline__ f32 third_lane(vu0_q v) {
    /* FAKEMATCH: the pin on t. The angle's word dies in the qmtc2.ni of the call, so sched1 puts that insn between the reads of y and z. The two
     * scratches are then apart and local-alloc gives both of them $v0; the disc has $v0 for y and $v1 for z. */
    register vu0_q t __asm__("$3");

    return vec_z_by(v, t);
}

/* The matrix of a turn round an axis. */
static __inline__ void spin_matrix(vu0_q *m, vu0_q axis, f32 angle) {
    f32 pair[2];
    s32 vf15;
    /* FAKEMATCH: the pin on lanes. Without it the angle's word takes $v0, the first free register, and the scratch of y goes to $v1; the disc
     * has the word and the result of the call in $a0. */
    register vu0_q lanes __asm__("$4");
    f32 x, y, z, s, c, xx, yy, zz;

    x = vec_x(axis);
    y = vec_y(axis);
    z = third_lane(axis);
    lanes = vu0_c60_by_word(angle, lanes, vf15);
    pair[0] = s = vec_x(lanes);
    pair[1] = c = vec_x(__builtin_prot3w(lanes));
    xx = x * x;
    yy = y * y;
    zz = z * z;
    m[0] = row_of(xx + (1.0f - xx) * c, x * y * (1.0f - c) + z * s, x * z * (1.0f - c) - y * s);
    m[1] = row_of(x * y * (1.0f - c) - z * s, yy + (1.0f - yy) * c, y * z * (1.0f - c) + x * s);
    m[2] = row_of(x * z * (1.0f - c) + y * s, y * z * (1.0f - c) - x * s, zz + (1.0f - zz) * c);
}

/* Moves a point. */
static __inline__ void add_to(vu0_q *point, vu0_q by) {
    *point = vu0_add_xyz(*point, by);
}

/* A vector with another length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_open_in(v, length, saved);
}

/* The cosine between an axis and a vector, which is scaled to length 1 on the way. */
static __inline__ f32 cosine_to(vu0_q axis, vu0_q way) {
    vu0_q saved[1], sum;
    s32 acc;

    vu0_normalize(&way);
    sum = vu0_sum_acc(vu0_mul(axis, way), vu0_ones(), acc);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Goes round the target until it is ahead. */
static __inline__ void go_round(Moby *moby, FlyerLeaderVars *vars) {
    Moby *aim = aim_of(vars);
    vu0_q way = vu0_sub_xyz(aim->position, moby->position);
    vu0_q axis = aim->fC0;
    f32 ahead;

    ahead = cosine_to(axis, way);

    if (ahead < math_cos(1.48352981f)) {
        moby_set_state(moby, 3, -1);
    } else {
        vu0_q by[3];
        vu0_q turn[3];
        vu0_q along, sum;
        s32 blocked;
        s32 i;

        spin_matrix(by, axis, 0.62831855f);
        sum = dot_sum(axis, way);
        turn[2] = vu0_rotated_axis();
        turn[1] = vu0_rotate_lanes(turn[2]);
        turn[0] = vu0_rotate_lanes(turn[1]);
        along = vu0_scale_xyz(axis, vu0_float_x(vu0_read_x(sum)));
        blocked = 1;
        for (i = 0; blocked && i < 10; i++) {
            vu0_q out = vu0_sub_xyz(vu0_add_xyz(moby->position, along), aim->position);
            vu0_q x, y, z;
            s32 acc;

            out = resized(out, 30.0f);
            x = turn[0];
            y = turn[1];
            z = turn[2];
            out = vu0_turn_xyz_by(out, x, y, z, acc);
            turn[0] = vu0_turn_row(by[0], x, y, z, acc);
            turn[1] = vu0_turn_row(by[1], x, y, z, acc);
            turn[2] = vu0_turn_row(by[2], x, y, z, acc);
            vars->place = vu0_add_xyz(aim->position, out);
            blocked = coll_test_line(&moby->position, &vars->place, 2, 0, 0);
        }
    }
    moby_steer_to_point(moby, 0.333333343f, 0.00833333377f, vars->place);
    vars->f25C = 10.0f;
    vars->turn_speed = 35.0f;
    vars->follow_speed = 22.0f;
}

/* Puts a part of the tail where it belongs behind the object. */
static __inline__ vu0_q part_place(vu0_q way, Moby *moby, Moby *part) {
    vu0_q away;
    vu0_q place;

    away = moby->position;
    away = vu0_sub_xyz(away, part->position);
    way = vu0_scale_xyz(way, vu0_float_x(dot(way, away)));
    place = part->position;
    place = vu0_add_xyz(place, way);
    return vu0_sub_xyz(place, moby->position);
}

/* Leaves the turn once the object has reached its place. The frame proves that this state has 0x90 bytes of its own; only the first 0x10 are used. */
static __inline__ void leave_turn(Moby *moby, FlyerLeaderVars *vars) {
    if (length_squared_xy(vu0_sub_xyz(moby->position, vars->place)) < 0.1f * 0.1f) {
        vu0_q room[8];

        flyer_wander_update(moby);
    }
}

/* Update of the flying object that circles what it aims at, lines up behind it and dives through it with its parts. */
void flyer_leader_update(Moby *moby) {
    FlyerLeaderVars *vars = moby->vars;

    if (moby->state == 0) {
        flyer_leader_init(moby);
        return;
    }
    if (moby->state == 7) {
        if (vars->f1D3 == 0)
            return;
        moby_set_state(moby, 6, -1);
    }
    if (flyer_leader_update_followers(moby))
        return;
    switch (moby->state_type) {
    case 0:
        if (vars->target_index >= 0 && vars->targets[vars->target_index] != 0)
            moby_set_state(moby, 3, 1);
        break;
    case 1:
        if (vars->target_index < 0 || vars->targets[vars->target_index] == 0) {
            stop_sound(moby, vars);
            moby_set_state(moby, 1, 0);
        }
        break;
    case 2:
        break;
    }
    vars->max_speed = 40.0f;
    switch (moby->state) {
    case 1:
        leave_turn(moby, vars);
        moby_steer_to_point(moby, 0.13333334f, 0.00416666688f, vars->place);
        vars->f25C = 10.0f;
        vars->turn_speed = 8.0f;
        vars->follow_speed = 9.0f;
        break;
    case 2:
        go_round(moby, vars);
        break;
    case 3: {
        Moby *target = aim_of(vars);
        vu0_q place = target->position;
        vu0_q way;
        f32 distance;
        f32 facing;

        place = vu0_add_xyz(place, vu0_scale_xyz(target->fC0, vu0_const_x(0x41F00000)));
        vars->place = place;
        moby_steer_to_point(moby, 0.200000018f, 0.0069444445f, place);
        way = vu0_sub_xyz(moby->position, target->position);
        distance = length(way);
        facing = dot(vu0_scale_xyz(way, vu0_float_x(1.0f / distance)), target->fC0);
        if (math_cos(0.261799395f) < facing && distance > 5.0f && distance < 35.0f)
            moby_set_state(moby, 4, -1);
        else if (facing < 0.0f)
            moby_set_state(moby, 2, -1);
        vars->f25C = 10.0f;
        vars->turn_speed = 25.0f;
        vars->follow_speed = 13.0f;
        break;
    }
    case 4: {
        Moby *target = aim_of(vars);
        f32 rate = 0.0f;
        f32 age;

        if (moby->state_frames < 60)
            rate = moby->state_frames / 60.0f;
        moby_steer_to_point(moby, rate * 0.200000018f, 0.0069444445f, vars->place);
        if (moby->state_frames >= 0xB5) {
            if (target != 0) {
                Moby *part;
                vu0_q way = vu0_resize_copy(vu0_sub_xyz(target->position, moby->position), 5.0f);

                vars->place = vu0_add_xyz(target->position, vu0_scale_xyz(way, vu0_const_x(0x40800000)));
                moby_set_state(moby, 5, -1);
                for (part = vars->first_follower; part != 0;) {
                    FlyerLeaderVars *own = part->vars;
                    vu0_q line = vu0_sub_xyz(vars->aim_position, moby->position);
                    vu0_q by;

                    vu0_normalize(&line);
                    by = part_place(line, moby, part);
                    own->f2C0 = vu0_add_xyz(vars->place, by);
                    part = own->next;
                }
            } else {
                moby_set_state(moby, 5, -1);
            }
        } else {
            if (moby->state_frames >= 0x5B && moby->state_frames < 0x97) {
                f32 step = vars->follower_count / 60.0f;
                s32 from = (moby->state_frames - 0x5B) * step;
                s32 to = (moby->state_frames - 0x5A) * step;
                Moby *part = vars->first_follower;
                s32 i;

                for (i = 0; i < from; i++)
                    part = part->vars->next;
                for (i = from; i < to; i++) {
                    FlyerLeaderVars *own = part->vars;

                    flyer_link_nearby(moby, part);
                    part = own->next;
                }
            }
            if (target != 0) {
                Moby *part;
                vu0_q way = vu0_resize_copy(vu0_sub_xyz(target->position, moby->position), 20.0f);
                vu0_q place = target->position;

                add_to(&place, way);
                for (part = vars->first_follower; part != 0;) {
                    FlyerLeaderVars *own = part->vars;
                    vu0_q line, by;

                    if (moby->state_frames < 60)
                        own->f2AC = 0;
                    line = vu0_sub_xyz(vars->aim_position, moby->position);
                    vu0_normalize(&line);
                    by = part_place(line, moby, part);
                    own->f2C0 = vu0_add_xyz(place, by);
                    part = own->next;
                }
            }
        }
        age = moby->state_frames / 180.0f;
        vars->turn_speed = 25.0f;
        vars->follow_speed = 13.0f;
        vars->f25C = age * (10.0f - 10.0f) + 10.0f;
        if (moby->state_frames >= 0x5B && !is_heard(moby, vars->sound))
            vars->sound = sound_play_class_on_moby(3, 4, moby, vars->first_follower->class_id);
        break;
    }
    case 5:
        if (state_begins(moby)) {
            sound_play_class_on_moby(4, 0, moby, vars->first_follower->class_id);
            sound_play_class_on_moby(6, 0, moby, vars->first_follower->class_id);
        }
        moby_steer_to_point(moby, 0.666666687f, 0.0111111114f, vars->place);
        vars->f25C = 10.0f;
        vars->turn_speed = 40.0f;
        vars->follow_speed = 40.0f;
        if (!is_heard(moby, vars->sound))
            vars->sound = sound_play_class_on_moby(3, 4, moby, 0x242C);
        if ((u8)is_near(moby, vars)) {
            stop_sound(moby, vars);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 6:
        spawn_effect_class_dispatch(&D_00222920, moby, &moby->position, &moby->fF0, 0, 0, 0);
        flyer_leader_gather_followers(moby);
        break;
    }
    flyer_leader_tick_age(moby);
}
