/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q basis[4];
    u8 pad60[0xA0 - 0x60];
    vu0_q position;
    u8 padB0[8];
    f32 yaw;
    u8 padBC[0x130 - 0xBC];
    vu0_q velocity;
    u8 pad140[0x10];
    vu0_q moved;
    u8 pad160[0x1A0 - 0x160];
    vu0_q f1A0;
    u8 pad1B0[4];
    f32 ownSpeed;
    u8 pad1B8[0x290 - 0x1B8];
    vu0_q ground;
    u8 pad2A0[0x2CC - 0x2A0];
    f32 groundDistance;
    u8 pad2D0[0x2F8 - 0x2D0];
    s16 f2F8;
    s16 f2FA;
    u8 pad2FC[0x370 - 0x2FC];
    s32 stateTimer;
    u8 pad374[0x5E0 - 0x374];
    vu0_q strafeDirection;
    u8 pad5F0[4];
    s16 strafing;
    u8 pad5F6[2];
    f32 strafeHeading;
    u8 pad5FC[0x658 - 0x5FC];
    f32 anim_frame;
    u8 pad65C[0x1780 - 0x65C];
    f32 speed;
    f32 goalSpeed;
    u8 pad1788[8];
    vu0_q direction;
    f32 moveAngle;
    f32 yawRate;
    f32 turnLeft;
    u8 pad17AC[0x1AE0 - 0x17AC];
    s32 cameraMode;
    u8 pad1AE4[0x1CC4 - 0x1AE4];
    f32 jump_forward_speed;
    u8 pad1CC8[0x1CE0 - 0x1CC8];
    vu0_q flip_travel_direction;
    vu0_q flip_facing_direction;
    u8 pad1D00[4];
    f32 jump_turn_speed;
    u8 pad1D08[6];
    u8 jump_falling;
    u8 pad1D0F[0x1D1E - 0x1D0F];
    s16 jump_frames_to_land;
    u8 pad1D20[0xC];
    f32 f1D2C;
    f32 flip_yaw;
    f32 flip_facing_yaw;
    u8 pad1D38[0xC];
    s32 flip_direction;
    f32 flip_entry_speed;
    f32 flip_speed;
    u8 pad1D50[0x10];
    vu0_q jump_preset_direction;
    u8 pad1D70[0x20];
    f32 gravity;
    s16 jump_wall_ahead;
    u8 pad1D96[7];
    u8 flip_while_strafing;
    u8 pad1D9E[0x1E60 - 0x1D9E];
    vu0_q push_velocity;
    u8 pad1E70[0x14];
    f32 coast_deceleration;
    u8 pad1E88[0x25C4 - 0x1E88];
    f32 timeScale;
    u8 pad25C8[4];
    s32 state;
    s32 substate;
    s32 stateType;
    u8 pad25D8[0x2659 - 0x25D8];
    u8 onSurface;
    u8 pad265A[0x2CE8 - 0x265A];
    f32 view_camera_yaw;
    u8 pad2CEC[4];
    vu0_q view_camera_basis;
    u8 pad2D00[0x2E08 - 0x2D00];
    f32 stickLength;
    u8 pad2E0C[0x2F00 - 0x2E0C];
    s32 pad;
    u8 pad2F04[0x2FC0 - 0x2F04];
    f32 speed_scale;
} Hero;

typedef struct {
    f32 value;
} Rate;

extern Rate hero_motion_rate_scale;
extern Rate seconds_per_frame;
extern Rate seconds_per_frame_squared;
extern s32 D_0021EEA8;
extern f32 hero_run_top_speed __attribute__((section(".data")));

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern f32 math_sin(f32);
extern f32 angle_sub_pal(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 math_approach(f32 *, f32, f32);
extern f32 angle_spring_step(f32 *, f32 *, s32, f32, f32, f32, f32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void hero_rotate_about_center(Hero *, f32, f32, f32);
extern s32 hero_get_held_weapon_id(Hero *);
extern void hero_turn_to_camera(Hero *);
extern void hero_turn_to_heading(Hero *, s32, f32, f32, f32);
extern void hero_approach_speed(Hero *, f32, f32);
extern void hero_steer_velocity(Hero *, f32);
extern void hero_get_point_ahead(Hero *, vu0_q *, vu0_q *, f32);
extern f32 hero_get_ground_speed(Hero *, vu0_q *);
extern void hero_set_point_height(Hero *, vu0_q *, vu0_q *, f32);
extern void hero_set_ground_length(Hero *, vu0_q *, vu0_q *, f32);

/* A rate times a factor, for the length of the frame. */
static __inline__ f32 paced(f32 rate, f32 factor, f32 timeScale) {
    return rate * factor * timeScale;
}

/* The vector (cos, sin, 0) of an angle times a length. */
static __inline__ vu0_q ahead(f32 angle, f32 length) {
    f32 pair[2];
    f32 s, c;
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    s = pair[0] = vec_x(lanes);
    c = pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(c * length, s * length), vu0_pair_const(0, 0));
}

/* The same vector, its low half built first. */
static __inline__ vu0_q level(f32 angle, f32 length) {
    f32 pair[2];
    f32 s, c;
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    s = pair[0] = vec_x(lanes);
    c = pair[1] = vec_x(__builtin_prot3w(lanes));
    return pcpyld_asm(0, vu0_quad_xy(c * length, s * length));
}

/* Whether the way from above to below a point in front of the hero is free. */
static __inline__ s32 probe(Hero *hero, f32 length) {
    vu0_q from, to;

    vu0_q v = hero->moved, r, sum, saved[2];
    s32 bits, q;

    vu0_resize_copy_begin(v, length, vu0_sum_xy(vu0_square(r)), r, sum, q);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xy %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xy %0, $vf0, $vf0" : "+j"(r));
    }
    r = vu0_add_xyz(r, hero->position);
    r = vu0_copy_z(r, hero->ground);
    from = r;
    from = vu0_add_z(r, vu0_const_x(0x40000000));
    to = r;
    to = vu0_sub_z(to, vu0_const_x(0x40400000));
    return coll_test_line(&from, &to, 2, 0, 0);
}

/* How far a vector points along the third axis of a matrix. */
static __inline__ f32 along(const vu0_q *v, const vu0_q *m) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(*v, m[2]), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Moves the hero's speed on for the state the hero is in. */
void hero_update_ground_movement(Hero *hero) {
    if (hero->state == 10) {
        hero->f1A0 = hero->push_velocity;
        hero->goalSpeed = hero->ownSpeed;
    } else if (hero->state == 16) {
        if (hero->stateTimer >= 0x2E) {
            math_approach(&hero->gravity, paced(seconds_per_frame_squared.value, 25.0f, hero->timeScale), paced(seconds_per_frame_squared.value, 7.0f, hero->timeScale));
        }
        if (hero->stateTimer < 0x2E) {
            hero->speed = hero->jump_forward_speed;
        } else {
            hero->speed = paced(seconds_per_frame.value, 3.5f, hero->timeScale);
        }
        hero_approach_speed(hero, paced(seconds_per_frame_squared.value, 44.0f, hero->timeScale), paced(seconds_per_frame_squared.value, 45.0f, hero->timeScale));
        hero_set_ground_length(hero, &hero->velocity, &hero->velocity, 0.0f);
        hero_get_point_ahead(hero, &hero->velocity, &hero->velocity, hero->goalSpeed);
    } else if (hero->state == 27) {
        if (hero->stateTimer >= 0x22) {
            hero_turn_to_heading(hero, 0, paced(hero_motion_rate_scale.value, 0.04f, hero->timeScale), paced(hero_motion_rate_scale.value, 0.2f, hero->timeScale), paced(seconds_per_frame.value, 15.009831f, hero->timeScale));
            hero_steer_velocity(hero, paced(seconds_per_frame_squared.value, 20.0f, hero->timeScale));
        }
        if (hero->anim_frame >= 13.0f && hero->anim_frame <= 30.0f) {
            if (hero->anim_frame > 27.0f) {
                math_approach(&hero->f1D2C, 0.0f, paced(seconds_per_frame_squared.value, 8.0f, hero->timeScale));
            } else {
                math_approach(&hero->f1D2C, paced(seconds_per_frame.value, 2.0f, hero->timeScale), paced(seconds_per_frame_squared.value, 8.0f, hero->timeScale));
            }
        }
        {
            /* Only the speed along the hero's third axis is kept. */
            vu0_q local = vu0_join(vu0_load_xy(hero->f1D2C, 0.0f), vu0_z_float_q(along(&hero->velocity, hero->basis)));

            hero->velocity = vu0_turn(local, hero->basis);
        }
    } else if (hero->state == 11) {
        s32 stopped;

        if ((hero->strafing != 0 || (hero->cameraMode == 1 && pad_pressed_within(0x28, 2, 0, hero->pad) != 0
            && hero_get_held_weapon_id(hero) != 1 && hero_get_held_weapon_id(hero) != 15))
        && hero->state != 16) {
            hero_turn_to_camera(hero);
        } else {
            hero->direction = hero->flip_facing_direction;
            hero->moveAngle = hero->flip_facing_yaw;
            hero_turn_to_heading(hero, 0, paced(hero_motion_rate_scale.value, 0.04f, hero->timeScale), paced(hero_motion_rate_scale.value, 0.2f, hero->timeScale), paced(seconds_per_frame.value, 6.981317f, hero->timeScale));
        }
        if (hero->flip_direction != -1) {
            hero->goalSpeed = hero->flip_entry_speed;
        } else {
            hero->goalSpeed = 0.0f;
        }
        stopped = 0;
        if (D_0021EEA8 == 0 && hero->groundDistance < 3.0f && hero->stateTimer >= 12) {
            if (!probe(hero, 0.57f) && !probe(hero, 5.5f)) {
                hero->flip_speed = 0.0f;
                stopped = 1;
            }
        }
        if (hero->flip_while_strafing) {
            if (!stopped) {
                f32 step = paced(seconds_per_frame.value, 5.5f, hero->timeScale) * hero->stickLength;
                f32 least = paced(seconds_per_frame.value, 2.0f, hero->timeScale);

                math_approach(&hero->flip_speed, step < least ? least : step, paced(seconds_per_frame_squared.value, 47.0f, hero->timeScale));
                hero->goalSpeed = hero->ownSpeed;
            }
        } else if (hero->jump_falling && hero->jump_frames_to_land < 10) {
            math_approach(&hero->flip_speed, 0.0f, paced(seconds_per_frame_squared.value, 8.0f, hero->timeScale));
        } else if (!stopped) {
            math_approach(&hero->flip_speed, paced(seconds_per_frame.value, 4.2f, hero->timeScale), paced(seconds_per_frame_squared.value, 8.0f, hero->timeScale));
        }
        if (!hero->onSurface) {
            hero->velocity = vu0_set_xy(hero->velocity, ahead(hero->flip_yaw, hero->flip_speed));
        } else {
            vu0_q part;

            hero_set_ground_length(hero, &part, &hero->flip_travel_direction, hero->flip_speed);
            hero_set_point_height(hero, &part, &part, 0.0f);
            hero_set_ground_length(hero, &hero->velocity, &hero->velocity, 0.0f);
            hero->velocity = vu0_add_xyz(hero->velocity, part);
        }
        if (!hero->onSurface && !hero->flip_while_strafing) {
            f32 side = hero->flip_entry_speed * math_sin(angle_distance(hero->flip_facing_yaw, hero->flip_yaw));

            hero->velocity = vu0_add_xy(hero->velocity, level(hero->flip_facing_yaw, side));
        }
        hero->f1A0 = hero->push_velocity;
    } else if (hero->state == 17) {
        hero->direction = hero->jump_preset_direction;
        hero->moveAngle = vec_w(hero->jump_preset_direction);
        if (hero->stateTimer >= 8) {
            hero_turn_to_heading(hero, -1, paced(hero_motion_rate_scale.value, 0.042f, hero->timeScale), paced(hero_motion_rate_scale.value, 0.2f, hero->timeScale), paced(seconds_per_frame.value, 11.868238f, hero->timeScale));
        }
        if (hero->stateTimer >= 7) {
            if (hero->f2F8 == 0) {
                hero->velocity = vu0_set_xy(hero->velocity, ahead(hero->moveAngle, paced(seconds_per_frame.value, 4.9f, hero->timeScale)));
            } else {
                vu0_q push;

                hero_set_ground_length(hero, &hero->velocity, &hero->velocity, 0.0f);
                push = vu0_resize_copy(hero->direction, paced(seconds_per_frame.value, 4.9f, hero->timeScale));
                hero->velocity = vu0_add_xyz(hero->velocity, push);
            }
        }
        hero->goalSpeed = hero->ownSpeed;
    } else {
        f32 step, limit;

        if (hero->state == 0x2C) {
            f32 yaw = hero->yaw;
            f32 left;

            hero->turnLeft = angle_spring_step(&yaw, &hero->yawRate, 0, hero->moveAngle, paced(hero_motion_rate_scale.value, 0.018f, hero->timeScale), paced(hero_motion_rate_scale.value, 0.2f, hero->timeScale), paced(seconds_per_frame.value, 7.330383f, hero->timeScale));
            left = angle_sub_pal(yaw, hero->yaw);
            hero_rotate_about_center(hero, 0.0f, 0.0f, left);
        } else {
            f32 angle = hero->moveAngle;
            vu0_q direction = hero->direction;

            if ((hero->strafing != 0 || (hero->cameraMode == 1 && pad_pressed_within(0x28, 2, 0, hero->pad) != 0
            && hero_get_held_weapon_id(hero) != 1 && hero_get_held_weapon_id(hero) != 15))
        && hero->state != 16) {
                hero->moveAngle = hero->view_camera_yaw;
                hero->direction = hero->view_camera_basis;
            }
            hero_turn_to_heading(hero, 0, paced(hero_motion_rate_scale.value, 0.04f, hero->timeScale), paced(hero_motion_rate_scale.value, 0.2f, hero->timeScale), hero->jump_turn_speed);
            if ((hero->strafing != 0 || (hero->cameraMode == 1 && pad_pressed_within(0x28, 2, 0, hero->pad) != 0
            && hero_get_held_weapon_id(hero) != 1 && hero_get_held_weapon_id(hero) != 15))
        && hero->state != 16) {
                hero->strafeHeading = angle;
                hero->strafeDirection = direction;
                hero->moveAngle = angle;
                hero->direction = direction;
            }
        }
        hero->f1A0 = hero->push_velocity;
        limit = paced(paced(hero_run_top_speed, seconds_per_frame.value, hero->timeScale), 0.2f, hero->speed_scale);
        step = paced(seconds_per_frame_squared.value, 20.0f, hero->timeScale);
        if (hero->speed < limit) {
            if (hero->stateType == 2) {
                f32 target = hero->coast_deceleration;
                f32 along = hero_get_ground_speed(hero, &hero->velocity);

                math_approach(&along, 0.0f, target);
                hero_set_ground_length(hero, &hero->velocity, &hero->velocity, along);
                return;
            }
            if (hero->f2FA) {
                step = paced(seconds_per_frame_squared.value, 11.0f, hero->timeScale);
            } else if (hero->jump_wall_ahead) {
                step = paced(seconds_per_frame_squared.value, 2.0f, hero->timeScale);
            } else {
                step = paced(seconds_per_frame_squared.value, 8.0f, hero->timeScale);
            }
        }
        hero_steer_velocity(hero, step);
    }
}
