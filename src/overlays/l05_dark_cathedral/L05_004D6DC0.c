/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* Puts a vector into the level plane. */
static __inline__ void clear_z(vu0_q *v) {
    *v = vu0_set_z(*v, vu0_const_x(0));
}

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
extern s32 D_0021EA5C;
extern s32 zero_vector[2];
extern u8 *moby_array;
extern s32 D_002237D0[2];
extern s32 dark_cathedral_boss_hero_death_count;
extern vu0_q camera_eye_position;
extern CameraShake view_cameras;
extern u8 *particle_texture_table_l05[];
extern Player *hero_list[];

extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 message_request(s16, s16, s16, s32, f32, f32, f32, f32);
extern void moby_delete(void *);
extern f32 moby_compute_anim_time(void *);
extern void moby_joint_world_position(void *, s32, vu0_q *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void moby_destroy_reward(void *);
extern void moby_set_anim(void *, s32, s32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_walk_to(void *, vu0_q, f32);
extern u8 func_004887D8(void *, s32);
extern Particle *particle_spawn_drifting_smoke(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, u32, s32);
extern s32 sound_play_moby(s32, s32, void *);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern Target *func_L00_00508518(void);
extern s32 anim_passed_frame_mp(void *, f32);
extern void hud_multiplier_set_level(s32, s32, s32);
extern void team_scoreboard_set_mark_count_forward(s32);
extern void moby_1c9e_spawn(void *, vu0_q *, f32, f32, f32, f32, f32, s32, u8, u8, s16, s16, s32);
extern void *charge_projectile_spawn(void *, void *, vu0_q *, f32, f32, f32, s32, f32);
extern void *blast_projectile_spawn(void *, vu0_q *, vu0_q *, s32, f32);
extern s32 encounter_refund_reinforcement(void *);
extern void spawn_link_clear(void *);
extern void message_cancel(s16, s32);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);
extern void moby_unit_disable(void *);
extern void moby_mover_turn_to_point(void *, vu0_q);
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

/* The level direction of an angle. */
static __inline__ vu0_q heading(f32 angle) {
    f32 pair[2];
    s32 vf15;
    u64 zw = vu0_pair_const(0, 0);

    vu0_sin_cos(angle, pair, vf15);
    return vu0_pack(vu0_pair_floats(pair[1], pair[0]), zw);
}

/* Points a vector along an angle on the level; its w is left alone. */
static __inline__ void face(vu0_q *v, f32 angle) {
    *v = vu0_set_xyz(*v, heading(angle));
}

/* The squared distance of two points on the level. */
static __inline__ f32 distance2_xy(vu0_q a, vu0_q b) {
    vu0_q d = vu0_sub_xyz(a, b);
    vu0_q saved[1];

    saved[0] = d = vu0_sum_xy(vu0_square(d));
    return vu0_read_x(d);
}

/* The level angle of the way from one point to another, read in either order. */
static __inline__ f32 angle_to(vu0_q from, vu0_q to) {
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

static __inline__ f32 angle_from(vu0_q to, vu0_q from) {
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* The length of a vector on the level. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* The quaternion of a turn about an axis. */
static __inline__ void axis_turn(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = axis;

    vu0_normalize_line(&unit);
    *quat = vu0_axis_quat(unit, angle * 0.5f);
}

/* A vector turned about an axis. */
static __inline__ void turn_about(vu0_q *v, vu0_q axis, f32 angle) {
    vu0_q quat, r = *v;

    axis_turn(&quat, axis, angle);
    *v = vu0_spin_back(r, vu0_scale(quat, vu0_root2_q()));
}

/* Whether the state is new; notes that it has been seen. */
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

/* Starts an animation unless it runs already. */
static __inline__ void animate(Moby *moby, s32 anim, s32 blend) {
    if (moby->anim != anim) {
        moby_set_anim(moby, anim, blend, 0.0f);
    }
}

/*
 * Runs the boss: its states, attacks, sounds and death. The sparks of state 8 start at a point whose x, y and z are set one by one,
 * and flat gets only its x, y and z: both are read before they are set, as on the disc, and only their w is left.
 */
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
            moby_set_state(moby, 4, 1);
            if (vars->f570 == 0) {
                vars->voice_timer = 2700;
                rand_below(1);
                switch (vars->variant & 3) {
                case 0:
                case 1:
                    message_request(0x2AF5, 0x449, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    break;
                case 2:
                    message_request(0x2AF6, 0x44A, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    vars->burst_line_countdown = 15;
                    break;
                case 3:
                    message_request(0x2AF7, 0x44B, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    break;
                case 4:
                    message_request(0x2AFE, 0x452, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    break;
                }
            }
            if (vars->f538 != -1) {
                moby_set_state(moby, 2, -1);
            }
        } else if (vars->f54C != -1 && moby_switch_is_satisfied(moby_array + (vars->f54C << 8)) && game_frame_count < 30) {
            dark_cathedral_boss_release(moby, 0);
            vars->f80 = 1;
        }
        break;
    case 1:
        if (vars->target == 0 && moby->state != 2 && moby->state != 3 && moby->state != 19) {
            vars->f570 = 1;
            moby_set_state(moby, 19, -1);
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
            animate(moby, 24, 6);
        }
        if (moby_follow_spline_by_index(moby, vars->f538, 0.16666667f)) {
            moby_set_state(moby, 4, -1);
            vars->f80 = 1;
        }
        break;
    case 3:
        message_cancel(0x2AFA, 1);
        message_cancel(0x2AF6, 1);
        message_cancel(0x2AF1, 1);
        message_cancel(0x2AF2, 1);
        message_cancel(0x2AF8, 1);
        message_cancel(0x2AFC, 1);
        message_cancel(0x2AFE, 1);
        message_cancel(0x2AF5, 1);
        message_cancel(0x2AF6, 1);
        message_cancel(0x2AF7, 1);
        vars->f85 = 2;
        vars->f570 = 1;
        vars->flags |= 0x400;
        vars->f80 = 0;
        vars->f82 = 0;
        moby->collision = 0;
        animate(moby, 24, 6);
        if (moby_follow_spline_by_index(moby, vars->f53C, 0.16666667f) || moby->timer > 1200) {
            dark_cathedral_boss_release(moby, 0);
            vars->f80 = 1;
            return;
        }
        break;
    case 19:
        vars->f85 = 2;
        animate(moby, 0, 10);
        if (vars->target != 0) {
            moby->collision = moby->class->collision;
            moby_set_state(moby, 4, 1);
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

        moby_walk_to(moby, vars->aim_point, 0.16666667f);
        if (distance2_xy(moby->position, vars->aim_point) < 256.0f) {
            if (angle_distance(moby->yaw, angle_to(moby->position, vars->aim_point)) < 0.34906584f) {
                ready = 1;
            }
        }
        if ((u8)ready) {
            if (vars->variant == 0 || vars->variant == 2) {
                animate(moby, 8, 10);
                moby_set_state(moby, 9, -1);
            } else {
                animate(moby, 6, 4);
                moby_set_state(moby, 8, -1);
            }
            vars->f85 = 2;
        }
        break;
    }
    case 5:
        vars->f85 = 2;
        dark_cathedral_boss_ease_yaw(moby);
        if (moby->timer > 45) {
            animate(moby, 2, 10);
            moby_set_state(moby, 6, -1);
        }
        break;
    case 6:
        vars->f85 = 2;
        dark_cathedral_boss_ease_yaw(moby);
        if (moby->animFlags & 2) {
            moby_set_state(moby, 4, -1);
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
                message_request(0x2AFA, 0x44E, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                vars->attack_line_countdown = 10;
                if (vars->voice_timer < 600) {
                    vars->voice_timer = 600;
                }
            }
        }
        if (moby->animFlags & 2) {
            if (vars->variant == 1 || vars->variant == 3) {
                animate(moby, 24, 10);
                moby_set_state(moby, 11, -1);
            } else {
                animate(moby, 8, 10);
                moby_set_state(moby, 9, -1);
            }
        }
        size = 0.75f;
        moby_joint_world_position(moby, 2, &position);
        yaw = angle_to(moby->position, camera_eye_position);
        side = 1;
        for (i = 4; i >= 0; i--) {
            vu0_q start, velocity;
            Particle *particle;
            f32 offset, speed, pitch;

            side = -side;
            offset = vu0_lane_x(position);
            offset += rand_range_signed(0.0f, size);
            start = vu0_set_x(start, vu0_float_x(offset));
            offset = vu0_lane_y(position);
            offset += rand_range_signed(0.0f, size);
            start = vu0_set_y(start, vu0_float_x(offset));
            offset = vu0_lane_z(position);
            offset += rand_range_signed(0.0f, size);
            start = vu0_set_z(start, vu0_float_x(offset));
            speed = rand_range(size * 0.5f * 0.016666668f, size * 0.016666668f);
            pitch = rand_range_signed(0.0f, 1.3962634f);
            velocity = vector_from_angles(D_002237D0, speed, angle_add(yaw, rand_range_signed(0.0f, 1.5707964f)), pitch);
            particle = particle_spawn_drifting_smoke(&start, 0.0f, 1.0f, 1.01f, size * 210000.0f, side, &velocity, 0x307F7F7F, 0);
            if (particle != 0) {
                ParticleVars *particle_vars;
                f32 spread;

                particle->render = 0x48;
                *(s16 *)&particle->alpha = rand_int(10, 20);
                particle_vars = (ParticleVars *)particle->vars;
                particle->f9 = 100;
                spread = rand_int(1, 10);
                particle->velocity = vu0_set_w(particle->velocity, vu0_w_float(spread));
                particle_vars->f4 = 3;
                particle_vars->fA = 0x7F;
                particle_vars->fB = particle->alpha;
                particle->texture = *particle_texture_table_l05[91];
            }
        }
        if (anim_passed_frame_mp(moby, 43.0f)) {
            vu0_q point;

            moby_joint_world_position(moby, 2, &point);
            moby_1c9e_spawn(moby, &point, 3.0f, 3.5f, 0.0f, 1.5f, 1.4f, 0, 0x7F, 0x30, 100, 75, 0);
            sound_play_moby(11, 0, moby);
        }
        if (anim_passed_frame_mp(moby, 44.0f)) {
            vu0_q point;

            view_cameras.f40 = 0.1f;
            view_cameras.f48 = 90;
            view_cameras.f20 = 0.2f;
            view_cameras.f28 = 60;
            view_cameras.f2C = 0;
            moby_joint_world_position(moby, 2, &point);
            point = vu0_add_z(point, vu0_const_x(0x3E800000));
            charge_projectile_spawn(moby, zero_vector, &point, 3.0f, 22.5f, 40.0f, 0, 0.0f);
            charge_projectile_spawn(moby, zero_vector, &point, 2.5f, 22.5f, 40.0f, 0, 0.0f);
        }
        {
            f32 frame = moby_compute_anim_time(moby);

            if (frame > 11.0f && frame < 38.0f) {
                moby_mover_turn_to_point(moby, vars->aim_point);
            }
        }
        break;
    }
    case 9:
        vars->f85 = 2;
        moby->anim_speed = 1.5f;
        if (first_frame(moby)) {
            if (--vars->burst_line_countdown <= 0 && moby->state != 3) {
                message_request(0x2AF6, 0x44A, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                vars->burst_line_countdown = 15;
                if (vars->voice_timer < 600) {
                    vars->voice_timer = 600;
                }
            }
        }
        dark_cathedral_boss_ease_yaw(moby);
        if (moby->timer > 120) {
            if (vars->variant == 0 || vars->variant == 2) {
                moby_set_state(moby, 15, -1);
                animate(moby, 1, 10);
            } else {
                animate(moby, 24, 10);
                moby_set_state(moby, 11, -1);
            }
        }
        if (anim_passed_frame_mp(moby, 3.0f)) {
            vu0_q muzzle, flat, direction;
            Target *target;

            moby_joint_world_position(moby, 3, &muzzle);
            sound_play_moby(3, 0, moby);
            target = func_L00_00508518();
            face(&flat, angle_add(angle_to(moby->position, target->position), -0.08726646f));
            direction = vu0_resize_at(&flat, rand_range(10.0f, 15.0f) * 0.016666668f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            moby_joint_world_position(moby, 4, &muzzle);
            target = func_L00_00508518();
            face(&flat, angle_add(angle_to(moby->position, target->position), 0.08726646f));
            direction = vu0_resize_at(&flat, rand_range(10.0f, 15.0f) * 0.016666668f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
        }
        if (anim_passed_frame_mp(moby, 14.0f)) {
            vu0_q muzzle, flat, direction;
            Target *target;

            moby_joint_world_position(moby, 5, &muzzle);
            sound_play_moby(3, 0, moby);
            target = func_L00_00508518();
            face(&flat, angle_add(angle_to(moby->position, target->position), -0.08726646f));
            direction = vu0_resize_at(&flat, rand_range(10.0f, 15.0f) * 0.016666668f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            moby_joint_world_position(moby, 6, &muzzle);
            target = func_L00_00508518();
            face(&flat, angle_add(angle_to(moby->position, target->position), 0.08726646f));
            direction = vu0_resize_at(&flat, rand_range(10.0f, 15.0f) * 0.016666668f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
        }
        if (anim_passed_frame_mp(moby, 25.0f)) {
            vu0_q muzzle, flat, direction;
            Target *target;

            moby_joint_world_position(moby, 7, &muzzle);
            sound_play_moby(3, 0, moby);
            target = func_L00_00508518();
            face(&flat, angle_add(angle_to(moby->position, target->position), -0.08726646f));
            direction = vu0_resize_at(&flat, rand_range(10.0f, 15.0f) * 0.016666668f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            moby_joint_world_position(moby, 8, &muzzle);
            target = func_L00_00508518();
            face(&flat, angle_add(angle_to(moby->position, target->position), 0.08726646f));
            direction = vu0_resize_at(&flat, rand_range(10.0f, 15.0f) * 0.016666668f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
        }
        break;
    case 11:
        vars->f85 = 2;
        moby_turn_toward_point(moby, vars->aim_point);
        if (moby->timer > 10) {
            animate(moby, 20, 10);
            moby->animFlags |= 0x10;
            moby_set_state(moby, 12, -1);
        }
        break;
    case 12:
        vars->f85 = 2;
        moby_turn_toward_point(moby, vars->aim_point);
        if (moby->animFlags & 2) {
            animate(moby, 21, 10);
            moby->animFlags &= ~0x10;
            moby_set_state(moby, 13, -1);
        }
        break;
    case 13:
        vars->f85 = 2;
        moby_turn_toward_point(moby, vars->aim_point);
        if (moby->timer > 300 && (moby->animFlags & 2)) {
            animate(moby, 22, 10);
            moby->animFlags |= 0x10;
            moby_set_state(moby, 14, -1);
        }
        if (anim_passed_frame_mp(moby, 2.0f)) {
            vu0_q start, path;
            f32 pitch;

            moby_joint_world_position(moby, 10, &start);
            path = vu0_sub_xyz(vars->aim_point, start);
            pitch = math_atan2(length_xy(path), vu0_lane_z(path));
            {
                f32 length = 0.13333334f;

                clear_z(&path);
                turn_about(&path, moby->up, -1.3089969f);
                path = vu0_set_z(path, vu0_float_x(-pitch));
                path = vu0_resize_at(&path, length);
            }
            bomblet_spawn_l05(&start, &path, 0, 0, 0);
            moby_joint_world_position(moby, 9, &start);
            path = vu0_sub_xyz(vars->aim_point, start);
            pitch = math_atan2(length_xy(path), vu0_lane_z(path));
            {
                f32 length = 0.13333334f;

                clear_z(&path);
                turn_about(&path, moby->up, 1.3089969f);
                path = vu0_set_z(path, vu0_float_x(-pitch));
                path = vu0_resize_at(&path, length);
            }
            bomblet_spawn_l05(&start, &path, 1, 0, 1);
        }
        break;
    case 14:
        vars->f85 = 2;
        func_004887D8(moby, 1);
        if (moby->animFlags & 2) {
            moby->animFlags &= ~0x10;
            moby_set_state(moby, 15, -1);
            animate(moby, 1, 10);
        }
        break;
    case 15:
        vars->f85 = 2;
        dark_cathedral_boss_ease_yaw(moby);
        if (moby->timer > 20) {
            animate(moby, 2, 10);
            moby_set_state(moby, 16, -1);
        }
        if (angle_distance(moby->yaw, angle_from(vars->aim_point, moby->position)) > 1.3962634f) {
            vars->volley_count = 0;
            moby_set_state(moby, 10, -1);
            animate(moby, 3, 10);
        }
        if (anim_passed_frame_mp(moby, 3.0f)) {
            vu0_q muzzle, flat, direction;
            Target *target;

            moby_joint_world_position(moby, 3, &muzzle);
            sound_play_moby(3, 0, moby);
            target = func_L00_00508518();
            face(&flat, angle_add(angle_to(moby->position, target->position), -0.08726646f));
            direction = vu0_resize_at(&flat, rand_range(10.0f, 15.0f) * 0.016666668f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            moby_joint_world_position(moby, 4, &muzzle);
            target = func_L00_00508518();
            face(&flat, angle_add(angle_to(moby->position, target->position), 0.08726646f));
            direction = vu0_resize_at(&flat, rand_range(10.0f, 15.0f) * 0.016666668f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
        }
        if (anim_passed_frame_mp(moby, 14.0f)) {
            vu0_q muzzle, flat, direction;
            Target *target;

            moby_joint_world_position(moby, 5, &muzzle);
            sound_play_moby(3, 0, moby);
            target = func_L00_00508518();
            face(&flat, angle_add(angle_to(moby->position, target->position), -0.08726646f));
            direction = vu0_resize_at(&flat, rand_range(10.0f, 15.0f) * 0.016666668f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            moby_joint_world_position(moby, 6, &muzzle);
            target = func_L00_00508518();
            face(&flat, angle_add(angle_to(moby->position, target->position), 0.08726646f));
            direction = vu0_resize_at(&flat, rand_range(10.0f, 15.0f) * 0.016666668f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
        }
        if (anim_passed_frame_mp(moby, 25.0f)) {
            vu0_q muzzle, flat, direction;
            Target *target;

            moby_joint_world_position(moby, 7, &muzzle);
            sound_play_moby(3, 0, moby);
            target = func_L00_00508518();
            face(&flat, angle_add(angle_to(moby->position, target->position), -0.08726646f));
            direction = vu0_resize_at(&flat, rand_range(10.0f, 15.0f) * 0.016666668f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            moby_joint_world_position(moby, 8, &muzzle);
            target = func_L00_00508518();
            face(&flat, angle_add(angle_to(moby->position, target->position), 0.08726646f));
            direction = vu0_resize_at(&flat, rand_range(10.0f, 15.0f) * 0.016666668f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
        }
        break;
    case 16:
        vars->f85 = 2;
        dark_cathedral_boss_ease_yaw(moby);
        if (anim_passed_frame_mp(moby, 1.0f)) {
            vu0_q start, path;

            moby_joint_world_position(vars->gun, 0, &start);
            path = vu0_sub_xyz(vars->aim_point, start);
            path = vu0_resize_at(&path, 0.8333334f);
            blast_projectile_spawn(moby, &path, &start, 0, vars->blast_damage);
            vars->volley_count++;
        }
        if (anim_passed_frame_mp(moby, 3.0f)) {
            vu0_q muzzle, flat, direction;
            Target *target;

            moby_joint_world_position(moby, 3, &muzzle);
            sound_play_moby(3, 0, moby);
            target = func_L00_00508518();
            face(&flat, angle_add(angle_to(moby->position, target->position), -0.08726646f));
            direction = vu0_resize_at(&flat, rand_range(10.0f, 15.0f) * 0.016666668f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            moby_joint_world_position(moby, 4, &muzzle);
            target = func_L00_00508518();
            face(&flat, angle_add(angle_to(moby->position, target->position), 0.08726646f));
            direction = vu0_resize_at(&flat, rand_range(10.0f, 15.0f) * 0.016666668f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
        }
        if (anim_passed_frame_mp(moby, 14.0f)) {
            vu0_q muzzle, flat, direction;
            Target *target;

            moby_joint_world_position(moby, 5, &muzzle);
            sound_play_moby(3, 0, moby);
            target = func_L00_00508518();
            face(&flat, angle_add(angle_to(moby->position, target->position), -0.08726646f));
            direction = vu0_resize_at(&flat, rand_range(10.0f, 15.0f) * 0.016666668f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            moby_joint_world_position(moby, 6, &muzzle);
            target = func_L00_00508518();
            face(&flat, angle_add(angle_to(moby->position, target->position), 0.08726646f));
            direction = vu0_resize_at(&flat, rand_range(10.0f, 15.0f) * 0.016666668f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
        }
        if (anim_passed_frame_mp(moby, 25.0f)) {
            vu0_q muzzle, flat, direction;
            Target *target;

            moby_joint_world_position(moby, 7, &muzzle);
            sound_play_moby(3, 0, moby);
            target = func_L00_00508518();
            face(&flat, angle_add(angle_to(moby->position, target->position), -0.08726646f));
            direction = vu0_resize_at(&flat, rand_range(10.0f, 15.0f) * 0.016666668f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            moby_joint_world_position(moby, 8, &muzzle);
            target = func_L00_00508518();
            face(&flat, angle_add(angle_to(moby->position, target->position), 0.08726646f));
            direction = vu0_resize_at(&flat, rand_range(10.0f, 15.0f) * 0.016666668f);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
            artillery_shell_spawn_l05(moby, &muzzle, &direction, 0, vars->shot_damage);
        }
        if (((moby->animFlags & 2) && vars->volley_count >= 8) || angle_distance(moby->yaw, angle_from(vars->aim_point, moby->position)) > 1.3962634f) {
            vars->volley_count = 0;
            moby_set_state(moby, 10, -1);
            animate(moby, 3, 10);
        }
        break;
    case 10:
        dark_cathedral_boss_ease_yaw(moby);
        vars->f85 = 2;
        if (moby->animFlags & 2) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 17:
        vars->f85 = 2;
        vars->f570 = 1;
        moby->animFlags |= 0x10;
        if (moby->animFlags & 2) {
            vu0_q point;

            moby_joint_world_position(moby, 3, &point);
            view_cameras.f40 = 0.05f;
            view_cameras.f48 = 30;
            view_cameras.f20 = 0.1f;
            view_cameras.f28 = 20;
            view_cameras.f2C = 0;
            moby_destroy_reward(moby);
            encounter_refund_reinforcement(moby);
            spawn_link_clear(moby);
            moby_unit_disable(moby);
            moby->flags &= ~0x41;
            moby_delete(vars->gun);
            vars->gun = 0;
            hud_multiplier_set_level(0, 0x400, 0);
            moby_set_state(moby, 18, 2);
            D_0021EA5C = 1;
            sound_play_moby(10, 0, moby);
            return;
        }
        break;
    }
    dark_cathedral_boss_reset_if_destroyed(moby, 1);
    dark_cathedral_boss_update_parts(moby);
    moby_set_far_drawing(moby, 32.0f, -1.0f, 0.0f);
}
