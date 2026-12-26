/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

/* A number of 60 Hz frames in 50 Hz frames. */
#define PAL_FRAMES(n) (((n) * 5 + 2) / 6)

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} Class;

typedef struct {
    u8 pad0[0x50];
    s32 flags;
    u8 pad54[0x80 - 0x54];
    u8 f80;
    u8 f81;
    u8 f82;
    u8 pad83[2];
    u8 f85;
    u8 pad86[0x288 - 0x86];
    u8 blast_damage;
    u8 shot_damage;
    u8 pad28A[0x310 - 0x28A];
    vu0_q aim_point;
    s32 target;
    u8 pad324[0x530 - 0x324];
    Moby *gun;
    u8 pad534[4];
    s32 f538;
    s32 f53C;
    u8 pad540[8];
    u8 volley_count;
    u8 variant;
    u8 fight_started;
    u8 pad54B;
    s32 f54C;
    u8 pad550[0x564 - 0x550];
    s32 attack_line_countdown;
    s32 burst_line_countdown;
    s32 voice_timer;
    s32 f570;
    s32 hero_death_counted;
} DarkCathedralBossVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *class;
    u8 pad28[0x34 - 0x28];
    u16 flags;
    u8 pad36[0x48 - 0x36];
    f32 anim_speed;
    u8 pad4C[0x54 - 0x4C];
    u8 anim;
    u8 animFlags;
    u8 pad56[0x69 - 0x56];
    u8 mode;
    u16 timer;
    u8 pad6C[0x98 - 0x6C];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    DarkCathedralBossVars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 once;
    u8 padBF[0xE0 - 0xBF];
    vu0_q up;
    u8 padF0[8];
    f32 yaw;
};

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
} Target;

typedef struct {
    u8 pad0[0x2E20];
    f32 health;
} Player;

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 render;
    u8 pad4[5];
    u8 f9;
    u8 alpha;
    u8 padB[0x20 - 0xB];
    u8 vars[0x10];
    vu0_q velocity;
} Particle;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[2];
    u8 fA;
    u8 fB;
} ParticleVars;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x40 - 0x30];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} CameraShake;

extern s32 game_state;
extern s32 game_frame_count;
extern s32 is_multiplayer;
extern s32 local_play_mode;
extern s32 D_0021EADC;
extern s32 D_00222A50[2];
extern u8 *D_00222C14;
extern s32 D_002238D0[2];
extern s32 dark_cathedral_boss_hero_death_count;
extern vu0_q camera_eye_position;
extern CameraShake view_cameras;
extern u8 *D_00295998[];
extern Player *hero_list[];

extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 message_request_pal(s16, s16, s16, s32, f32, f32, f32, f32);
extern void moby_delete_pal(void *);
extern f32 moby_compute_anim_time(void *);
extern void moby_joint_world_position_pal(void *, s32, vu0_q *);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern void moby_destroy_reward(void *);
extern void moby_set_anim(void *, s32, s32, f32);
extern void func_00474368(void *, s32, s32);
extern void moby_walk_to_pal(void *, vu0_q, f32);
extern u8 func_00489290(void *, s32);
extern Particle *particle_spawn_drifting_smoke(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, u32, s32);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern Target *func_L00_00508A18(void);
extern s32 anim_passed_frame_mp(void *, f32);
extern void hud_multiplier_set_level(s32, s32, s32);
extern void team_scoreboard_set_mark_count_forward(s32);
extern void moby_1c9e_spawn(void *, vu0_q *, f32, f32, f32, f32, f32, s32, u8, u8, s16, s16, s32);
extern void *charge_projectile_spawn(void *, void *, vu0_q *, f32, f32, f32, s32, f32);
extern s32 blast_projectile_spawn(void *, vu0_q *, vu0_q *, s32, f32);
extern s32 encounter_refund_reinforcement(void *);
extern void spawn_link_clear_pal(void *);
extern void message_cancel_pal(s16, s32);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);
extern void moby_unit_disable_pal(void *);
extern void moby_mover_turn_to_point_pal(void *, vu0_q);
extern s32 moby_turn_toward_point(void *, vu0_q);
extern s32 moby_follow_spline_by_index(void *, s32, f32);
extern s32 moby_switch_is_satisfied(void *);
extern void bomblet_spawn_l05(vu0_q *, vu0_q *, s32, s32, s32);
extern s32 artillery_shell_spawn_l05(void *, vu0_q *, vu0_q *, s32, f32);
extern void dark_cathedral_boss_init(void *);
extern s32 dark_cathedral_boss_update_damage(void *);
extern void dark_cathedral_boss_reset_if_destroyed(void *, s32);
extern void dark_cathedral_boss_update_parts(void *);
extern void dark_cathedral_boss_release(void *, s32);
extern void dark_cathedral_boss_ease_yaw(void *);
extern s32 turret_area_is_clear(void *);

/*
 * Takes the height out of *v.
 * The zero is set in front of the load of *v; the other way round $vf1 and $vf2 change places in state 13.
 * Its place in the frame depends on this line and on the path of the file: gcse.c numbers the values that it keeps by a hash,
 * and the hash of an asm holds its file name and line. Here the value is about 690, and it must be between 541 and 758
 * (the hashes of vu0_clear and vu0_ones). If the helper or the file moves, check the frame offsets 0x350 to 0x370.
 */
static __inline__ void level(vu0_q *v) {
    vu0_q zero;

    __asm__("li %0, 0" : "=r"(zero));
    *v = vu0_set_z(*v, zero);
}

static __inline__ vu0_q set_x(vu0_q v, vu0_q x) {
    __asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q set_y(vu0_q v, vu0_q y) {
    __asm__("vaddx.y %0, $vf0, %1x" : "+j"(v) : "j"(y));
    return v;
}

/* v with the level direction of an angle; its w stays. */
static __inline__ void unit_direction(vu0_q *v, f32 angle, u64 zw) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    *v = vu0_set_xyz(*v, vu0_join(vu0_quad_floats(sc[1], sc[0]), zw));
}

static __inline__ f32 distance2_xy(vu0_q a, vu0_q b) {
    vu0_q d = vu0_sub_xyz(a, b);
    vu0_q saved[1];

    saved[0] = d = vu0_sum_xy(vu0_square(d));
    return vu0_read_x(d);
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

static __inline__ f32 angle_to(vu0_q from, vu0_q to) {
    return math_atan2_pal(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

static __inline__ f32 angle_from(vu0_q to, vu0_q from) {
    return math_atan2_pal(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* The quaternion of a turn about an axis of length 1. */
static __inline__ vu0_q unit_quat(vu0_q axis, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    return vu0_sub_y_w(vu0_scale_xyz(axis, lanes), vu0_clear(), lanes);
}

/* vu0_normalize as a macro: its steps stand on one source line. */
#define normalize(unit)                                                          \
    {                                                                            \
        vu0_q saved_[2], sum_;                                                   \
        s32 bits_, acc_, q_;                                                     \
        sum_ = vu0_sum_acc(vu0_mul(*(unit), *(unit)), vu0_ones(), acc_);         \
        saved_[0] = sum_;                                                        \
        __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q_) : "j"(sum_));                  \
        bits_ = vu0_low_word(sum_); \
        if (bits_) {                                                             \
            vu0_q r_;                                                            \
            __asm__("vwaitq" : : );                                              \
            r_ = *(unit);                                                        \
            __asm__("vmulq.xyz %0, %0, Q" : "+j"(r_), "=h"(q_) : "1"(q_));       \
            *(unit) = r_;                                                        \
        } else {                                                                 \
            vu0_q zero_;                                                         \
            __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero_));                    \
            *(unit) = saved_[1] = zero_;                                         \
        }                                                                        \
    }

/* The quaternion of a turn about an axis of any length. */
static __inline__ void axis_quat(vu0_q *quat, const vu0_q *axis, f32 angle) {
    vu0_q unit;
    vu0_q *place = &unit;

    unit = *axis;
    normalize(place);
    *quat = unit_quat(unit, angle);
}

/* A quaternion scaled for the turn. */
static __inline__ vu0_q scaled(const vu0_q *quat) {
    return vu0_scale(*quat, vu0_root2_x());
}

/* Turns the vector *v about an axis into *out. */
static __inline__ void turn(vu0_q *out, const vu0_q *v, const vu0_q *axis, f32 angle) {
    vu0_q in = *v, quat;

    axis_quat(&quat, axis, angle);
    *out = vu0_spin_back(in, scaled(&quat));
}

static __inline__ s32 first_frame(Moby *moby) {
    s32 first;

    if ((moby->once ^ 1) & 1) {
        moby->once |= 1;
        first = 1;
    } else {
        first = 0;
    }
    return first;
}

static __inline__ void animate(Moby *moby, s32 anim, s32 blend) {
    if (moby->anim != anim) {
        moby_set_anim(moby, anim, blend, 0.0f);
    }
}

/* FAKEMATCH: the disc saves $s0, which holds the word of the root of 2, with sq. The word is a 32-bit variable, and GCC saves
 * with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void dark_cathedral_boss_update(Moby *moby) __attribute__((register_precision(s0, 128)));

/* Runs the boss: its states, attacks, sounds and death. */
void dark_cathedral_boss_update(Moby *moby) {
    DarkCathedralBossVars *vars = moby->vars;

    if (moby->state == 0) {
        dark_cathedral_boss_init(moby);
    }
    if (dark_cathedral_boss_update_damage(moby)) {
        return;
    }
    if (game_state == 2) {
        moby->flags |= 0x41;
        if (vars->gun != 0) {
            vars->gun->flags |= 0x41;
        }
        return;
    }
    switch (moby->mode) {
    case 0:
        moby->collision = 0;
        if (turret_area_is_clear(moby)) {
            vars->fight_started = 1;
            hud_multiplier_set_level(0, 0x400, 1);
            team_scoreboard_set_mark_count_forward(30128);
            moby->collision = moby->class->collision;
            func_00474368(moby, 4, 1);
            if (vars->f570 == 0) {
                vars->voice_timer = 2250;
                rand_below_pal(1);
                switch (vars->variant & 3) {
                case 0:
                case 1:
                    message_request_pal(0x2AF5, 0x449, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    break;
                case 2:
                    message_request_pal(0x2AF6, 0x44A, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    vars->burst_line_countdown = 15;
                    break;
                case 3:
                    message_request_pal(0x2AF7, 0x44B, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    break;
                case 4:
                    message_request_pal(0x2AFE, 0x452, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    break;
                }
            }
            if (vars->f538 != -1) {
                func_00474368(moby, 2, -1);
            }
        } else if (vars->f54C != -1 && moby_switch_is_satisfied(D_00222C14 + (vars->f54C << 8)) && game_frame_count < 30) {
            dark_cathedral_boss_release(moby, 0);
            vars->f80 = 1;
        }
        break;
    case 1:
        if (vars->target == 0 && moby->state != 2 && moby->state != 3 && moby->state != 19) {
            vars->f570 = 1;
            func_00474368(moby, 19, -1);
        }
        break;
    case 2:
        break;
    }
    switch (moby->state) {
    case 1:
        break;
    case 2:
        vars->f85 = 2;
        vars->f80 = 0;
        vars->flags |= 0x400;
        if (first_frame(moby)) {
            animate(moby, 24, 5);
        }
        if (moby_follow_spline_by_index(moby, vars->f538, 0.20000002f)) {
            func_00474368(moby, 4, -1);
            vars->f80 = 1;
        }
        break;
    case 3:
        message_cancel_pal(0x2AFA, 1);
        message_cancel_pal(0x2AF6, 1);
        message_cancel_pal(0x2AF1, 1);
        message_cancel_pal(0x2AF2, 1);
        message_cancel_pal(0x2AF8, 1);
        message_cancel_pal(0x2AFC, 1);
        message_cancel_pal(0x2AFE, 1);
        message_cancel_pal(0x2AF5, 1);
        message_cancel_pal(0x2AF6, 1);
        message_cancel_pal(0x2AF7, 1);
        vars->f85 = 2;
        vars->f570 = 1;
        vars->flags |= 0x400;
        vars->f80 = 0;
        vars->f82 = 0;
        moby->collision = 0;
        animate(moby, 24, 5);
        if (moby_follow_spline_by_index(moby, vars->f53C, 0.20000002f) || moby->timer > 1000) {
            dark_cathedral_boss_release(moby, 0);
            vars->f80 = 1;
            return;
        }
        break;
    case 19:
        vars->f85 = 2;
        animate(moby, 0, 8);
        if (vars->target != 0) {
            moby->collision = moby->class->collision;
            func_00474368(moby, 4, 1);
            vars->f570 = 0;
        }
        if (hero_list[0]->health <= 0.0f && vars->hero_death_counted == 0) {
            if (is_multiplayer == 0 && local_play_mode == 1 && hero_list[1]->health <= 0.0f) {
                if (vars->variant >= 2) {
                    dark_cathedral_boss_hero_death_count++;
                }
                vars->hero_death_counted = 1;
            } else if (is_multiplayer != 0 || local_play_mode != 1) {
                if (vars->variant >= 2) {
                    dark_cathedral_boss_hero_death_count++;
                }
                vars->hero_death_counted = 1;
            }
        }
        break;
    case 4: {
        s32 ready = 0;

        moby_walk_to_pal(moby, vars->aim_point, 0.20000002f);
        if (distance2_xy(moby->position, vars->aim_point) < 256.0f) {
            if (angle_distance(moby->yaw, angle_to(moby->position, vars->aim_point)) < 0.34906584f) {
                ready = 1;
            }
        }
        if ((u8)ready) {
            if (vars->variant == 0 || vars->variant == 2) {
                animate(moby, 8, 8);
                func_00474368(moby, 9, -1);
            } else {
                animate(moby, 6, 3);
                func_00474368(moby, 8, -1);
            }
            vars->f85 = 2;
        }
        break;
    }
    case 5:
        vars->f85 = 2;
        dark_cathedral_boss_ease_yaw(moby);
        if (moby->timer > 37) {
            animate(moby, 2, 8);
            func_00474368(moby, 6, -1);
        }
        break;
    case 6:
        vars->f85 = 2;
        dark_cathedral_boss_ease_yaw(moby);
        if (moby->animFlags & 2) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 8: {
        vu0_q position;
        f32 size;
        f32 yaw;
        s32 side;
        s32 i;

        vars->f85 = 2;
        if (first_frame(moby)) {
            if (--vars->attack_line_countdown <= 0 && moby->state != 3) {
                message_request_pal(0x2AFA, 0x44E, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                vars->attack_line_countdown = 10;
                if (vars->voice_timer < 500) {
                    vars->voice_timer = 500;
                }
            }
        }
        if (moby->animFlags & 2) {
            if (vars->variant == 1 || vars->variant == 3) {
                animate(moby, 24, 8);
                func_00474368(moby, 11, -1);
            } else {
                animate(moby, 8, 8);
                func_00474368(moby, 9, -1);
            }
        }
        size = 0.75f;
        moby_joint_world_position_pal(moby, 2, &position);
        yaw = angle_to(moby->position, camera_eye_position);
        side = 1;
        for (i = 0; i < 5; i++) {
            vu0_q start, velocity;
            Particle *particle;
            f32 offset, speed, pitch;

            side = -side;
            offset = vu0_lane_x(position);
            offset += rand_range_signed_pal(0.0f, size);
            start = set_x(start, vu0_float_x(offset));
            offset = vu0_lane_y(position);
            offset += rand_range_signed_pal(0.0f, size);
            start = set_y(start, vu0_float_x(offset));
            offset = vu0_lane_z(position);
            offset += rand_range_signed_pal(0.0f, size);
            start = vu0_set_z(start, vu0_float_x(offset));
            speed = rand_range_pal(size * 0.5f * 0.020000001f, size * 0.020000001f);
            pitch = rand_range_signed_pal(0.0f, 1.3962634f);
            velocity = vector_from_angles_pal(D_002238D0, speed, angle_add_pal(yaw, rand_range_signed_pal(0.0f, 1.5707964f)), pitch);
            particle = particle_spawn_drifting_smoke(&start, 0.0f, 1.0f, 1.01f, size * 210000.0f, side, &velocity, 0x307F7F7F, 0);
            if (particle != 0) {
                ParticleVars *particle_vars;
                vu0_q spread;

                particle->render = 0x48;
                *(s16 *)&particle->alpha = PAL_FRAMES(rand_int_pal(10, 20));
                particle_vars = (ParticleVars *)particle->vars;
                particle->f9 = 100;
                spread = vu0_w_float(PAL_FRAMES(rand_int_pal(1, 10)));
                particle->velocity = vu0_set_w(particle->velocity, spread);
                particle_vars->f4 = 3;
                particle_vars->fA = 0x7F;
                particle_vars->fB = particle->alpha;
                particle->texture = *D_00295998[91];
            }
        }
        if (anim_passed_frame_mp(moby, 43.0f)) {
            vu0_q point;

            moby_joint_world_position_pal(moby, 2, &point);
            moby_1c9e_spawn(moby, &point, 3.0f, 3.5f, 0.0f, 1.5f, 1.4f, 0, 0x7F, 0x30, 100, 75, 0);
            sound_play_moby_pal(11, 0, moby);
        }
        if (anim_passed_frame_mp(moby, 44.0f)) {
            vu0_q point;

            view_cameras.f40 = 0.1f;
            view_cameras.f48 = 75;
            view_cameras.f20 = 0.2f;
            view_cameras.f28 = 50;
            view_cameras.f2C = 0;
            moby_joint_world_position_pal(moby, 2, &point);
            point = vu0_add_z(point, vu0_const_x(0x3E800000));
            charge_projectile_spawn(moby, D_00222A50, &point, 3.0f, 22.5f, 40.0f, 0, 0.0f);
            charge_projectile_spawn(moby, D_00222A50, &point, 2.5f, 22.5f, 40.0f, 0, 0.0f);
        }
        {
            f32 frame = moby_compute_anim_time(moby);

            if (frame > 11.0f && frame < 38.0f) {
                moby_mover_turn_to_point_pal(moby, vars->aim_point);
            }
        }
        break;
    }
    case 9:
        vars->f85 = 2;
        moby->anim_speed = 1.5f;
        if (first_frame(moby)) {
            if (--vars->burst_line_countdown <= 0 && moby->state != 3) {
                message_request_pal(0x2AF6, 0x44A, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                vars->burst_line_countdown = 15;
                if (vars->voice_timer < 500) {
                    vars->voice_timer = 500;
                }
            }
        }
        dark_cathedral_boss_ease_yaw(moby);
        if (moby->timer > 100) {
            if (vars->variant == 0 || vars->variant == 2) {
                func_00474368(moby, 15, -1);
                animate(moby, 1, 8);
            } else {
                animate(moby, 24, 8);
                func_00474368(moby, 11, -1);
            }
        }
        if (anim_passed_frame_mp(moby, 3.0f)) {
            vu0_q muzzle, direction, left;
            Target *target;

            moby_joint_world_position_pal(moby, 3, &muzzle);
            sound_play_moby_pal(3, 0, moby);
            target = func_L00_00508A18();
            unit_direction(&left, angle_add_pal(angle_to(moby->position, target->position), -0.08726646f), vu0_pair_const(0, 0));
            direction = vu0_resize_at(&left, rand_range_pal(10.0f, 15.0f) * 0.020000001f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            moby_joint_world_position_pal(moby, 4, &muzzle);
            target = func_L00_00508A18();
            unit_direction(&left, angle_add_pal(angle_to(moby->position, target->position), 0.08726646f), vu0_pair_const(0, 0));
            direction = vu0_resize_at(&left, rand_range_pal(10.0f, 15.0f) * 0.020000001f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
        }
        if (anim_passed_frame_mp(moby, 14.0f)) {
            vu0_q muzzle, direction, left;
            Target *target;

            moby_joint_world_position_pal(moby, 5, &muzzle);
            sound_play_moby_pal(3, 0, moby);
            target = func_L00_00508A18();
            unit_direction(&left, angle_add_pal(angle_to(moby->position, target->position), -0.08726646f), vu0_pair_const(0, 0));
            direction = vu0_resize_at(&left, rand_range_pal(10.0f, 15.0f) * 0.020000001f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            moby_joint_world_position_pal(moby, 6, &muzzle);
            target = func_L00_00508A18();
            unit_direction(&left, angle_add_pal(angle_to(moby->position, target->position), 0.08726646f), vu0_pair_const(0, 0));
            direction = vu0_resize_at(&left, rand_range_pal(10.0f, 15.0f) * 0.020000001f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
        }
        if (anim_passed_frame_mp(moby, 25.0f)) {
            vu0_q muzzle, direction, left;
            Target *target;

            moby_joint_world_position_pal(moby, 7, &muzzle);
            sound_play_moby_pal(3, 0, moby);
            target = func_L00_00508A18();
            unit_direction(&left, angle_add_pal(angle_to(moby->position, target->position), -0.08726646f), vu0_pair_const(0, 0));
            direction = vu0_resize_at(&left, rand_range_pal(10.0f, 15.0f) * 0.020000001f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            moby_joint_world_position_pal(moby, 8, &muzzle);
            target = func_L00_00508A18();
            unit_direction(&left, angle_add_pal(angle_to(moby->position, target->position), 0.08726646f), vu0_pair_const(0, 0));
            direction = vu0_resize_at(&left, rand_range_pal(10.0f, 15.0f) * 0.020000001f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
        }
        break;
    case 11:
        vars->f85 = 2;
        moby_turn_toward_point(moby, vars->aim_point);
        if (moby->timer > 8) {
            animate(moby, 20, 8);
            moby->animFlags |= 0x10;
            func_00474368(moby, 12, -1);
        }
        break;
    case 12:
        vars->f85 = 2;
        moby_turn_toward_point(moby, vars->aim_point);
        if (moby->animFlags & 2) {
            animate(moby, 21, 8);
            moby->animFlags &= ~0x10;
            func_00474368(moby, 13, -1);
        }
        break;
    case 13:
        vars->f85 = 2;
        moby_turn_toward_point(moby, vars->aim_point);
        if (moby->timer > 250 && (moby->animFlags & 2)) {
            animate(moby, 22, 8);
            moby->animFlags |= 0x10;
            func_00474368(moby, 14, -1);
        }
        if (anim_passed_frame_mp(moby, 2.0f)) {
            vu0_q start, path;
            f32 pitch;

            moby_joint_world_position_pal(moby, 10, &start);
            path = vu0_sub_xyz(vars->aim_point, start);
            pitch = math_atan2_pal(length_xy(path), vu0_lane_z(path));
            level(&path);
            turn(&path, &path, &moby->up, -1.3089969f);
            path = vu0_set_z(path, vu0_float_x(-pitch));
            path = vu0_resize_at(&path, 0.16000001f);
            bomblet_spawn_l05(&start, &path, 0, 0, 0);
            moby_joint_world_position_pal(moby, 9, &start);
            path = vu0_sub_xyz(vars->aim_point, start);
            pitch = math_atan2_pal(length_xy(path), vu0_lane_z(path));
            level(&path);
            turn(&path, &path, &moby->up, 1.3089969f);
            path = vu0_set_z(path, vu0_float_x(-pitch));
            path = vu0_resize_at(&path, 0.16000001f);
            bomblet_spawn_l05(&start, &path, 1, 0, 1);
        }
        break;
    case 14:
        vars->f85 = 2;
        func_00489290(moby, 1);
        if (moby->animFlags & 2) {
            moby->animFlags &= ~0x10;
            func_00474368(moby, 15, -1);
            animate(moby, 1, 8);
        }
        break;
    case 15:
        vars->f85 = 2;
        dark_cathedral_boss_ease_yaw(moby);
        if (moby->timer > 17) {
            animate(moby, 2, 8);
            func_00474368(moby, 16, -1);
        }
        if (angle_distance(moby->yaw, angle_from(vars->aim_point, moby->position)) > 1.3962634f) {
            vars->volley_count = 0;
            func_00474368(moby, 10, -1);
            animate(moby, 3, 8);
        }
        if (anim_passed_frame_mp(moby, 3.0f)) {
            vu0_q muzzle, direction, left;
            Target *target;

            moby_joint_world_position_pal(moby, 3, &muzzle);
            sound_play_moby_pal(3, 0, moby);
            target = func_L00_00508A18();
            unit_direction(&left, angle_add_pal(angle_to(moby->position, target->position), -0.08726646f), vu0_pair_const(0, 0));
            direction = vu0_resize_at(&left, rand_range_pal(10.0f, 15.0f) * 0.020000001f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            moby_joint_world_position_pal(moby, 4, &muzzle);
            target = func_L00_00508A18();
            unit_direction(&left, angle_add_pal(angle_to(moby->position, target->position), 0.08726646f), vu0_pair_const(0, 0));
            direction = vu0_resize_at(&left, rand_range_pal(10.0f, 15.0f) * 0.020000001f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
        }
        if (anim_passed_frame_mp(moby, 14.0f)) {
            vu0_q muzzle, direction, left;
            Target *target;

            moby_joint_world_position_pal(moby, 5, &muzzle);
            sound_play_moby_pal(3, 0, moby);
            target = func_L00_00508A18();
            unit_direction(&left, angle_add_pal(angle_to(moby->position, target->position), -0.08726646f), vu0_pair_const(0, 0));
            direction = vu0_resize_at(&left, rand_range_pal(10.0f, 15.0f) * 0.020000001f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            moby_joint_world_position_pal(moby, 6, &muzzle);
            target = func_L00_00508A18();
            unit_direction(&left, angle_add_pal(angle_to(moby->position, target->position), 0.08726646f), vu0_pair_const(0, 0));
            direction = vu0_resize_at(&left, rand_range_pal(10.0f, 15.0f) * 0.020000001f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
        }
        if (anim_passed_frame_mp(moby, 25.0f)) {
            vu0_q muzzle, direction, left;
            Target *target;

            moby_joint_world_position_pal(moby, 7, &muzzle);
            sound_play_moby_pal(3, 0, moby);
            target = func_L00_00508A18();
            unit_direction(&left, angle_add_pal(angle_to(moby->position, target->position), -0.08726646f), vu0_pair_const(0, 0));
            direction = vu0_resize_at(&left, rand_range_pal(10.0f, 15.0f) * 0.020000001f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            moby_joint_world_position_pal(moby, 8, &muzzle);
            target = func_L00_00508A18();
            unit_direction(&left, angle_add_pal(angle_to(moby->position, target->position), 0.08726646f), vu0_pair_const(0, 0));
            direction = vu0_resize_at(&left, rand_range_pal(10.0f, 15.0f) * 0.020000001f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
        }
        break;
    case 16:
        vars->f85 = 2;
        dark_cathedral_boss_ease_yaw(moby);
        if (anim_passed_frame_mp(moby, 1.0f)) {
            vu0_q start, path;

            moby_joint_world_position_pal(vars->gun, 0, &start);
            path = vu0_sub_xyz(vars->aim_point, start);
            path = vu0_resize_at(&path, 1.0000001f);
            blast_projectile_spawn(moby, &path, &start, 0, vars->blast_damage);
            vars->volley_count++;
        }
        if (anim_passed_frame_mp(moby, 3.0f)) {
            vu0_q muzzle, direction, left;
            Target *target;

            moby_joint_world_position_pal(moby, 3, &muzzle);
            sound_play_moby_pal(3, 0, moby);
            target = func_L00_00508A18();
            unit_direction(&left, angle_add_pal(angle_to(moby->position, target->position), -0.08726646f), vu0_pair_const(0, 0));
            direction = vu0_resize_at(&left, rand_range_pal(10.0f, 15.0f) * 0.020000001f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            moby_joint_world_position_pal(moby, 4, &muzzle);
            target = func_L00_00508A18();
            unit_direction(&left, angle_add_pal(angle_to(moby->position, target->position), 0.08726646f), vu0_pair_const(0, 0));
            direction = vu0_resize_at(&left, rand_range_pal(10.0f, 15.0f) * 0.020000001f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
        }
        if (anim_passed_frame_mp(moby, 14.0f)) {
            vu0_q muzzle, direction, left;
            Target *target;

            moby_joint_world_position_pal(moby, 5, &muzzle);
            sound_play_moby_pal(3, 0, moby);
            target = func_L00_00508A18();
            unit_direction(&left, angle_add_pal(angle_to(moby->position, target->position), -0.08726646f), vu0_pair_const(0, 0));
            direction = vu0_resize_at(&left, rand_range_pal(10.0f, 15.0f) * 0.020000001f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            moby_joint_world_position_pal(moby, 6, &muzzle);
            target = func_L00_00508A18();
            unit_direction(&left, angle_add_pal(angle_to(moby->position, target->position), 0.08726646f), vu0_pair_const(0, 0));
            direction = vu0_resize_at(&left, rand_range_pal(10.0f, 15.0f) * 0.020000001f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
        }
        if (anim_passed_frame_mp(moby, 25.0f)) {
            vu0_q muzzle, direction, left;
            Target *target;

            moby_joint_world_position_pal(moby, 7, &muzzle);
            sound_play_moby_pal(3, 0, moby);
            target = func_L00_00508A18();
            unit_direction(&left, angle_add_pal(angle_to(moby->position, target->position), -0.08726646f), vu0_pair_const(0, 0));
            direction = vu0_resize_at(&left, rand_range_pal(10.0f, 15.0f) * 0.020000001f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            moby_joint_world_position_pal(moby, 8, &muzzle);
            target = func_L00_00508A18();
            unit_direction(&left, angle_add_pal(angle_to(moby->position, target->position), 0.08726646f), vu0_pair_const(0, 0));
            direction = vu0_resize_at(&left, rand_range_pal(10.0f, 15.0f) * 0.020000001f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
        }
        if (((moby->animFlags & 2) && vars->volley_count >= 8) || angle_distance(moby->yaw, angle_from(vars->aim_point, moby->position)) > 1.3962634f) {
            vars->volley_count = 0;
            func_00474368(moby, 10, -1);
            animate(moby, 3, 8);
        }
        break;
    case 10:
        dark_cathedral_boss_ease_yaw(moby);
        vars->f85 = 2;
        if (moby->animFlags & 2) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 17:
        vars->f85 = 2;
        vars->f570 = 1;
        moby->animFlags |= 0x10;
        if (moby->animFlags & 2) {
            vu0_q point;

            moby_joint_world_position_pal(moby, 3, &point);
            view_cameras.f40 = 0.05f;
            view_cameras.f48 = 25;
            view_cameras.f20 = 0.1f;
            view_cameras.f28 = 17;
            view_cameras.f2C = 0;
            moby_destroy_reward(moby);
            encounter_refund_reinforcement(moby);
            spawn_link_clear_pal(moby);
            moby_unit_disable_pal(moby);
            moby->flags &= ~0x41;
            moby_delete_pal(vars->gun);
            vars->gun = 0;
            hud_multiplier_set_level(0, 0x400, 0);
            func_00474368(moby, 18, 2);
            D_0021EADC = 1;
            sound_play_moby_pal(10, 0, moby);
            return;
        }
        break;
    }
    dark_cathedral_boss_reset_if_destroyed(moby, 1);
    dark_cathedral_boss_update_parts(moby);
    moby_set_far_drawing(moby, 32.0f, -1.0f, 0.0f);
}
