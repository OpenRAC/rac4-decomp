/* cflags: -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct Pad Pad;

typedef struct {
    u8 pad000[0x20];
    vu0_q f20;
    u8 pad030[0x88];
    f32 yaw;
    u8 pad0BC[0x74];
    vu0_q velocity;
    u8 pad140[0x30];
    vu0_q f170;
    u8 pad180[0x34];
    f32 f1B4;
    u8 pad1B8[0x146];
    s16 airborne_frames;
    u8 pad300[0xB4];
    s32 frames_since_aim;
    u8 pad3B8[0x18];
    s16 edge_guard_timer;
    u8 pad3D2[0x62];
    u8 water_surface;
    u8 pad435[0x1AB];
    vu0_q strafe_move_direction;
    u8 pad5F0[4];
    s16 strafe_timer;
    u8 strafe_anim_enabled;
    u8 pad5F7;
    f32 strafe_move_heading;
    u8 pad5FC[0x1184];
    f32 target_speed;
    u8 pad1784[0xC];
    vu0_q target_direction;
    f32 target_yaw;
    u8 pad17A4[4];
    f32 turn_angle;
    u8 pad17AC[0x334];
    s32 view_mode;
    u8 pad1AE4[0x18C];
    vu0_q walk_stick_direction;
    u8 pad1C80[8];
    f32 walk_stick_yaw;
    u8 walk_move_along_stick;
    u8 pad1C8D[2];
    u8 walk_sharp_turn;
    s32 walk_heading_held;
    u8 pad1C94[0x1CC];
    vu0_q push_velocity;
    f32 f1E70;
    u8 pad1E74[0x4A0];
    s32 weapon_equip_state;
    s32 weapon_id;
    u8 pad231C[0x2A8];
    f32 time_scale;
    u8 pad25C8[4];
    s32 state;
    s32 substate;
    u8 pad25D4[0x84];
    u8 f2658;
    u8 gravity_mode;
    u8 pad265A[7];
    u8 is_wading;
    u8 pad2662[0x7A6];
    f32 stick_amount;
    u8 pad2E0C[8];
    f32 f2E14;
    u8 pad2E18[0x20];
    f32 stick_raw_length;
    u8 pad2E3C[0xC4];
    Pad *f2F00;
} Hero;

/* A rate per second. */
typedef struct {
    f32 value;
} Rate;

extern Rate hero_motion_rate_scale;
extern Rate seconds_per_frame;
extern Rate seconds_per_frame_squared;

extern s32 pad_pressed_within(s32, s32, s32, Pad *);
extern f32 pad_stick_angle_back(s32, Pad *);
extern f32 angle_distance(f32, f32);
extern void hero_spawn_wake_puffs(Hero *, s32, s32);
extern void hero_spawn_water_ripple(Hero *, s32, s32);
extern void hero_emit_gray_particles(Hero *, s32, s32);
extern void hero_spawn_particle_burst(Hero *, s32, s32, s32);
extern s32 hero_get_held_weapon_id(Hero *);
extern void hero_update_strafe(Hero *);
extern void hero_update_target_speed(Hero *);
extern void hero_turn_to_heading(Hero *, s32, f32, f32, f32);
extern void hero_turn_by_stick(Hero *);
extern void hero_approach_speed(Hero *, f32, f32);
extern void hero_set_velocity_from_speed(Hero *, f32);
extern void hero_set_velocity_in_direction(Hero *, const vu0_q *);
extern void hero_slide_off_steep_slope(Hero *);
extern void hero_block_steep_ground(Hero *, s32);
extern f32 hero_dot_facing(Hero *, vu0_q);
extern void hero_update_joint_leans(Hero *);
extern s32 hero_stop_before_drop(Hero *, f32, f32, f32);
extern void hero_apply_gravity(Hero *, vu0_q *, vu0_q *, f32);

/* A rate per second as a step of this frame. */
static __inline__ f32 paced(f32 rate, f32 k, f32 dt) {
    return rate * k * dt;
}

/* The part of a turn that an angle is. */
static __inline__ f32 part_of(f32 angle, f32 whole) {
    return angle / whole;
}

/* The smaller of a value and its limit. */
static __inline__ f32 at_most(f32 value, f32 limit) {
    return value > limit ? limit : value;
}

/* The larger of a value and its limit. */
static __inline__ f32 at_least(f32 value, f32 limit) {
    return value < limit ? limit : value;
}

/* Whether the hero keeps facing one way while he moves: the strafe lock is on, or the strafe button is held in
 * the mode that allows it and no held item forbids it. */
#define STRAFES(hero)                                                                                      \
    (((hero)->strafe_timer != 0 ||                                                                                 \
      ((hero)->view_mode == 1 && func_00490330(0x28, 2, 0, (hero)->f2F00) && func_005167E8(hero) != 1 &&       \
       func_005167E8(hero) != 0xF)) &&                                                                     \
     (hero)->state != 0x10)

/* State of the hero while he walks: makes water splashes, notices a sharp turn, turns and speeds him up by the
 * stick and the camera mode, and moves him. */
void hero_update_walking(Hero *hero) {
    s32 wet = 0;
    f32 scale;
    f32 accel;
    f32 decel;
    f32 turn;

    if (hero->water_surface != 0 && hero->f2E14 < 0.25f) {
        wet = 1;
    }
    if (hero->is_wading != 0 || wet) {
        if (seconds_per_frame.value * hero->time_scale < hero->f1B4) {
            hero_spawn_wake_puffs(hero, 0, 2);
        }
        if (paced(seconds_per_frame.value, 0.5f, hero->time_scale) < hero->f1B4) {
            hero_spawn_water_ripple(hero, 0x28, 5);
            hero_emit_gray_particles(hero, 2, 4);
        }
        hero_spawn_particle_burst(hero, 5, 2, 0);
    }
    if (!STRAFES(hero)) {
        f32 angle;

        if (hero->f1B4 < paced(seconds_per_frame.value, 1.7f, hero->time_scale)) {
            hero->walk_move_along_stick = 1;
            if (fabs_asm(hero->turn_angle) > 2.0943952f && hero->stick_amount == 1.0f) {
                hero->walk_sharp_turn = 1;
            }
        }
        angle = pad_stick_angle_back(1, hero->f2F00);
        if (angle_distance(angle, pad_stick_angle_back(7, hero->f2F00)) > 1.9198622f &&
            fabs_asm(hero->turn_angle) > 1.2217305f && hero->stick_amount == 1.0f) {
            hero->walk_sharp_turn = 1;
            hero->walk_move_along_stick = 1;
        }
        if (fabs_asm(hero->turn_angle) < 0.08726646f) {
            hero->walk_move_along_stick = 0;
        }
    }
    if (hero->frames_since_aim < 2 && fabs_asm(hero->turn_angle) > 1.5707964f && hero->strafe_anim_enabled != 0) {
        hero->walk_sharp_turn = 1;
        hero->walk_move_along_stick = 1;
    }
    if (hero->walk_sharp_turn != 0 && fabs_asm(hero->turn_angle) < 0.06981317f) {
        hero->walk_sharp_turn = 0;
    }
    if (hero->stick_amount < 0.2f) {
        if (hero->walk_heading_held != 0) {
            hero->walk_sharp_turn = 1;
        }
        hero->target_direction = hero->walk_stick_direction;
        hero->target_yaw = hero->walk_stick_yaw;
        hero->target_speed = 0.0f;
    } else {
        s32 item;

        hero_update_target_speed(hero);
        item = -1;
        if (hero->weapon_equip_state == 2) {
            item = hero->weapon_id;
        }
        if (item == 1 && (hero->stick_raw_length == 1.0f || hero->walk_heading_held != 0) && hero->f2658 == 0) {
            hero->walk_stick_direction = hero->target_direction;
            hero->walk_stick_yaw = hero->target_yaw;
            hero->walk_heading_held = 1;
        } else {
            hero->walk_stick_direction = hero->f20;
            hero->walk_stick_yaw = hero->yaw;
        }
    }
    if (hero->f1E70 > 0.0f) {
        hero->target_speed += hero_dot_facing(hero, hero->push_velocity);
        hero->target_speed = at_least(hero->target_speed, paced(seconds_per_frame.value, 0.7f, hero->time_scale));
        qzero(&hero->push_velocity);
    }
    scale = 1.0f;
    if (STRAFES(hero)) {
        hero_update_strafe(hero);
    } else {
        hero->strafe_move_heading = hero->yaw;
        hero->strafe_move_direction = hero->f20;
        if (hero->substate == 1 && hero->walk_sharp_turn == 0 && hero->f2658 == 0) {
            hero_turn_to_heading(hero, 0, paced(hero_motion_rate_scale.value, 0.037f, hero->time_scale),
                          paced(hero_motion_rate_scale.value, 0.13f, hero->time_scale),
                          paced(seconds_per_frame.value, 12.217304f, hero->time_scale));
        } else {
            f32 away = fabs_asm(hero->turn_angle);

            if (hero->stick_amount < 0.9f || (hero->f2658 != 0 && hero->walk_sharp_turn == 0)) {
                if (away > 0.7853982f) {
                    scale = 0.0f;
                }
            }
            hero_turn_by_stick(hero);
        }
    }
    hero_update_joint_leans(hero);
    if (hero->walk_sharp_turn != 0) {
        f32 limit = paced(seconds_per_frame.value, 7.25f, hero->time_scale) -
                    part_of(paced(seconds_per_frame.value, 5.5f, hero->time_scale) * fabs_asm(hero->turn_angle), 3.1415927f);

        limit = at_least(limit, 0.0f);
        hero->target_speed = at_most(hero->target_speed, limit);
    }
    accel = paced(seconds_per_frame_squared.value, 37.0f, hero->time_scale) * scale;
    decel = paced(seconds_per_frame_squared.value, 30.0f, hero->time_scale);
    if (hero->walk_sharp_turn != 0) {
        f32 part = 2.6179938f - hero->turn_angle;

        part = at_most(part, 1.0f);
        part = at_least(part, 0.2f);
        hero->target_speed *= part;
        decel = paced(seconds_per_frame_squared.value, 17.0f, hero->time_scale);
    }
    turn = fabs_asm(hero->turn_angle);
    if (hero->stick_amount < 0.75f && turn > 0.61086524f) {
        f32 part = 1.0f - turn * 0.4f;

        part = at_least(part, 0.0f);
        hero->target_speed *= part;
    }
    hero_approach_speed(hero, accel, decel);
    if (hero->walk_move_along_stick != 0 || STRAFES(hero)) {
        if (hero->gravity_mode == 0) {
            hero_set_velocity_from_speed(hero, STRAFES(hero) ? hero->strafe_move_heading : hero->target_yaw);
        } else if (STRAFES(hero)) {
            hero_set_velocity_in_direction(hero, &hero->strafe_move_direction);
        } else {
            hero_set_velocity_in_direction(hero, &hero->target_direction);
        }
    } else {
        hero_set_velocity_from_speed(hero, 99999.0f);
    }
    hero_block_steep_ground(hero, 0);
    if (hero->edge_guard_timer != 0) {
        hero_stop_before_drop(hero, 5.0f, 0.2f, 0.35f);
    }
    if (hero->airborne_frames != 0) {
        hero_apply_gravity(hero, &hero->velocity, &hero->f170, paced(seconds_per_frame_squared.value, 25.0f, hero->time_scale));
        hero_slide_off_steep_slope(hero);
    } else {
        hero_apply_gravity(hero, &hero->velocity, &hero->velocity, paced(seconds_per_frame_squared.value, 54.0f, hero->time_scale));
    }
}
