/* cflags: @divpad -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x38];
    void (*f38)(Hero *);
} Class;

typedef struct {
    u8 pad0[0x44];
    f32 anim_frame;
    u8 pad48[0xC];
    u8 anim_id;
} Moby;

struct Hero {
    u8 pad0000[0x14];
    Class *methods;
    u8 pad0018[0x88];
    vu0_q position;
    u8 pad00B0[0x80];
    vu0_q velocity;
    u8 pad0140[0x20];
    vu0_q movement;
    vu0_q f170;
    u8 pad0180[0x34];
    f32 f1B4;
    u8 pad01B8[0x4];
    f32 f1BC;
    u8 pad01C0[0xC0];
    vu0_q ground_position;
    u8 pad0290[0x3C];
    f32 height_above_ground;
    u8 pad02D0[0x1C];
    s32 f2EC;
    u8 pad02F0[0xE];
    s16 airborne_frames;
    u8 pad0300[0xBA];
    s16 input_lock_timer;
    u8 pad03BC[0x7B];
    u8 f437;
    u8 pad0438[0x1BC];
    s16 strafe_timer;
    u8 pad05F6[0x4A];
    f32 anim_speed;
    u8 pad0644[0x14];
    f32 anim_frame;
    u8 pad065C[0x1124];
    s32 f1780;
    u8 pad1784[0xC];
    vu0_q target_direction;
    f32 target_yaw;
    f32 yaw_rate;
    u8 pad17A8[0x1C8];
    vu0_q f1970;
    u8 pad1980[0x30];
    f32 camera_heading;
    u8 pad19B4[0x358];
    u8 jump_landed_frames;
    u8 pad1D0D[0x8B7];
    f32 time_scale;
    u8 pad25C8[0x4];
    s32 state;
    u8 pad25D0[0x8];
    s32 previous_state;
    u8 pad25DC[0x8];
    s32 second_previous_state;
    s32 second_previous_state_type;
    u8 pad25EC[0x6E];
    u8 is_firing;
    u8 pad265B[0x6];
    u8 is_wading;
    u8 f2662;
    u8 pad2663[0xA];
    u8 is_local;
    u8 pad266E[0x76];
    s32 inventory;
    u8 pad26E8[0x600];
    f32 view_camera_yaw;
    u8 pad2CEC[0x4];
    vu0_q view_camera_basis;
    u8 pad2D00[0x120];
    f32 health;
    u8 pad2E24[0xC];
    f32 brake_rate;
    u8 pad2E34[0x99];
    u8 crouched;
    u8 crouch_throwing;
    u8 pad2ECF[0x1];
    u8 crouch_kept;
    u8 pad2ED1[0x1F];
    Moby *moby;
    u8 pad2EF4[0x1C];
    s32 player_index;
};

typedef struct {
    u8 pad0[0xA8];
    u8 camera_modes[8];
} GameSettings;

typedef struct {
    f32 value;
} Rate;

extern GameSettings game_settings;
extern Rate hero_motion_rate_scale, seconds_per_frame, seconds_per_frame_squared;
extern s32 D_00220C60;

extern s32 hero_get_weapon_anim(Hero *, s32);
extern void hero_set_anim_speed_to_frame(Hero *, f32, f32, f32, f32);
extern void hero_spawn_water_ripple(Hero *, s32, s32);
extern void hero_read_stick_movement(Hero *, s32, f32);
extern void hero_turn_to_heading(Hero *, s32, f32, f32, f32);
extern void hero_approach_speed(Hero *, f32, f32);
extern void hero_slide_off_steep_slope(Hero *);
extern void hero_block_steep_ground(Hero *, s32);
extern void hero_brake_ground_velocity(Hero *, f32);
extern s32 hero_stop_before_drop(Hero *, f32, f32, f32);
extern s32 hero_end_weapon_action(Hero *);
extern void hero_set_anim(Hero *, s32, s32, s32, f32);
extern void hero_apply_gravity(Hero *, vu0_q *, vu0_q *, f32);
extern s32 weapon_is_owned(s32, s32);

/* A rate per second as a step of this frame. */
static __inline__ f32 paced(f32 rate, f32 k, f32 dt) {
    return rate * k * dt;
}

/* A speed measured by a rate per second, as a step of this frame. The factor 5 / 6 (whole is 6) converts a 60 Hz step;
   whole is an argument because -ffast-math makes a multiplication of a constant divisor. */
static __inline__ f32 share_of(f32 speed, f32 whole, f32 rate, f32 k, f32 dt) { return speed * 5.0f / whole / (rate * k * dt); }

/* The smaller of a value and its limit. */
static __inline__ f32 at_most(f32 value, f32 limit) {
    return value > limit ? limit : value;
}

/* The larger of a value and its limit. */
static __inline__ f32 at_least(f32 value, f32 limit) {
    return value < limit ? limit : value;
}

/* Clears a vector. */
static __inline__ void clear(vu0_q *v) {
    qzero(v);
}

/* Says whether the hero stands still or is held by one of two flags. */
static __inline__ s32 is_held(Hero *hero) {
    return hero->state == 1 || hero->state == 0x1D || hero->crouch_throwing || hero->crouch_kept;
}

/* State handler for standing: turns the hero to the stick, plays the turn or idle animation, brakes and moves him. */
void hero_update_standing(Hero *hero) {
    f32 brake;
    u8 held;

    if ((hero->previous_state == 0x76 || hero->previous_state == 0x94) && hero->state == 0x99) {
        hero->methods->f38(hero);
        return;
    }
    if (hero->is_wading) {
        hero_spawn_water_ripple(hero, 0xF, 0x1E);
    }
    hero_stop_before_drop(hero, 3.7f, 0.0f, 0.35f);
    if (game_settings.camera_modes[hero->player_index] || ((held = is_held(hero)) != 0 && (hero->f2662 || !hero->is_local))) {
        hero->target_direction = hero->f1970;
        hero->target_yaw = hero->camera_heading;
    } else if (hero->strafe_timer) {
        hero->target_direction = hero->view_camera_basis;
        hero->target_yaw = hero->view_camera_yaw;
    } else {
        hero_read_stick_movement(hero, 0, 1.0f);
    }
    if (hero->state == 3 && hero_end_weapon_action(hero)) {
        return;
    }
    if (!hero->crouch_throwing && !hero->input_lock_timer) {
        if (hero->state == 4 || hero->state == 1 || hero->state == 0x1D || hero->crouched) {
            if (hero->state == 4) {
                hero_turn_to_heading(hero, 0, paced(hero_motion_rate_scale.value, 0.002f, hero->time_scale),
                              paced(hero_motion_rate_scale.value, 0.07f, hero->time_scale),
                              paced(seconds_per_frame.value, 6.981317f, hero->time_scale));
            } else {
                hero_turn_to_heading(hero, 0, paced(hero_motion_rate_scale.value, 0.037f, hero->time_scale),
                              paced(hero_motion_rate_scale.value, 0.13f, hero->time_scale),
                              paced(seconds_per_frame.value, 12.217304f, hero->time_scale));
            }
            if (paced(seconds_per_frame.value, 0.34906584f, hero->time_scale) < fabs_asm(hero->yaw_rate)) {
                s32 sequence = 6;

                if (hero->moby->anim_id != sequence && hero->anim_frame >= 21.0f) {
                    s32 frames = 7;

                    if (hero->health == 1.0f) {
                        frames = 10;
                    }
                    if (hero->second_previous_state == 0x22 || hero->previous_state == 0x22) {
                        frames = 12;
                    }
                    if (hero->second_previous_state == 0x85 || hero->previous_state == 0x85) {
                        frames = 12;
                    }
                    if (hero->previous_state == 0x13 || hero->previous_state == 0x91) {
                        frames = 11;
                    }
                    if (hero->second_previous_state == 6 || hero->second_previous_state == 0x2C) {
                        frames = 15;
                    }
                    if (hero->second_previous_state_type == 4 && hero->jump_landed_frames >= 5) {
                        frames = 11;
                    }
                    if (sequence == 6) {
                        hero_set_anim(hero, sequence, D_00220C60, 0, frames);
                    } else {
                        hero_set_anim(hero, sequence, 0, 0, frames);
                    }
                    hero->anim_speed = at_most(at_least(share_of(fabs_asm(hero->yaw_rate), 6.0f, seconds_per_frame.value, 3.3161256f, hero->time_scale), 0.55f), 2.5f);
                }
            } else if (hero->yaw_rate == 0.0f && !hero->is_firing) {
                if (hero->moby->anim_id != hero_get_weapon_anim(hero, 0)) {
                    hero_set_anim(hero, hero_get_weapon_anim(hero, 0), 0, 0, 6.0f);
                }
            }
        }
    }
    hero->f1780 = 0;
    if (hero->state == 3) {
        f32 left;

        brake = paced(seconds_per_frame_squared.value, 27.0f, hero->time_scale) * at_most(hero->f1BC + 1.0f, 1.0f);
        hero->brake_rate = brake;
        left = hero->f1B4 / brake;
        if (left > 4.0f && hero->moby->anim_frame < 5.5f) {
            hero_set_anim_speed_to_frame(hero, 13.0f, left, 0.5f, -1.0f);
            hero->anim_speed = at_most(hero->anim_speed, 1.1f);
        } else if (hero->moby->anim_frame > 6.5f) {
            hero->anim_speed = 1.0f;
        }
    } else if (hero->state == 4 || hero->crouched) {
        brake = paced(seconds_per_frame_squared.value, 27.0f, hero->time_scale);
    } else {
        brake = paced(seconds_per_frame_squared.value, 17.7f, hero->time_scale);
    }
    hero_approach_speed(hero, 0.0f, brake);
    clear(&hero->velocity);
    hero_brake_ground_velocity(hero, brake);
    if (hero->f437 && weapon_is_owned(hero->inventory, 0x12)) {
        if (hero->height_above_ground > 0.2f) {
            hero_apply_gravity(hero, &hero->velocity, &hero->movement, paced(seconds_per_frame_squared.value, 22.0f, hero->time_scale));
            return;
        }
        hero_apply_gravity(hero, &hero->velocity, &hero->velocity, paced(seconds_per_frame_squared.value, 54.0f, hero->time_scale));
        if (hero->f2EC) {
            hero->position = hero->ground_position;
            hero->height_above_ground = 0.0f;
            hero->airborne_frames = 0;
        }
        return;
    }
    hero_block_steep_ground(hero, 0);
    if (hero->airborne_frames) {
        if (hero->state != 0x94) {
            hero_apply_gravity(hero, &hero->velocity, &hero->f170, paced(seconds_per_frame_squared.value, 25.0f, hero->time_scale));
            hero_slide_off_steep_slope(hero);
        }
    } else if (hero->state != 0x94) {
        hero_apply_gravity(hero, &hero->velocity, &hero->velocity, paced(seconds_per_frame_squared.value, 54.0f, hero->time_scale));
    }
}
