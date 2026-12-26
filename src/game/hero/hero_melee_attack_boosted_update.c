/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 kind;
    u8 pad08[0x20 - 0x8];
    s32 frame_limit;
    u8 pad24[0x2C - 0x24];
} MeleeAttackStep;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Target;

typedef struct {
    u8 pad00[0x54];
    u8 anim_id;
} Moby;

typedef struct {
    u8 pad0000[0xA0];
    vu0_q position;
    u8 pad00B0[0xB8 - 0xB0];
    f32 yaw;
    u8 pad00BC[0x130 - 0xBC];
    vu0_q velocity[4];
    vu0_q f170;
    u8 pad0180[0x2FE - 0x180];
    s16 airborne_frames;
    u8 pad0300[0x370 - 0x300];
    s32 state_frames;
    u8 pad0374[0x640 - 0x374];
    f32 anim_speed;
    u8 pad0644[0x64C - 0x644];
    s32 f64C;
    u8 pad0650[0x658 - 0x650];
    f32 anim_frame;
    u8 pad065C[0x1780 - 0x65C];
    f32 target_speed;
    u8 pad1784[0x1790 - 0x1784];
    vu0_q target_direction;
    f32 target_yaw;
    u8 pad17A4[0x1810 - 0x17A4];
    vu0_q input_direction;
    u8 pad1820[0x1834 - 0x1820];
    Target *target;
    s32 has_input;
    f32 input_yaw;
    u8 pad1840[0x1844 - 0x1840];
    f32 lunge_scale;
    u8 pad1848[0x184C - 0x1848];
    s16 attack_index;
    u8 pad184E[0x2309 - 0x184E];
    u8 f2309;
    u8 pad230A[0x25C4 - 0x230A];
    f32 time_scale;
    u8 pad25C8[0x2659 - 0x25C8];
    u8 gravity_mode;
    u8 pad265A[0x26E4 - 0x265A];
    s32 inventory;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *moby;
} Hero;

typedef struct {
    f32 value;
} Rate;

extern MeleeAttackStep hero_attack_timings[];
extern Rate hero_motion_rate_scale;
extern Rate seconds_per_frame;
extern Rate seconds_per_frame_squared;
extern s32 is_online_game;
extern s32 D_0021EE28;
extern f32 angle_sub(f32, f32);
extern f32 math_approach(f32 *, f32, f32);
extern void hero_turn_to_heading(Hero *, s32, f32, f32, f32);
extern void hero_approach_speed(Hero *, f32, f32);
extern void hero_set_velocity_from_speed(Hero *, f32);
extern void hero_set_velocity_in_direction(Hero *, const vu0_q *);
extern void hero_pick_lock_on_target(Hero *, f32, f32, f32);
extern f32 hero_local_heading(Hero *, const vu0_q *, s32);
extern void hero_stop_before_drop(Hero *, f32, f32, f32);
extern void hero_apply_gravity(Hero *, vu0_q *, vu0_q *, f32);
extern s32 alpha_mod_installed_count(s32, s32, s32);

/* Returns rate times factor times step. */
static __inline__ f32 paced(f32 rate, f32 factor, f32 step) {
    return rate * factor * step;
}

/* Returns value divided by divisor. */
static __inline__ f32 ratio(f32 value, f32 divisor) {
    return value / divisor;
}

/* Returns the distance between a and b in the xy plane. */
static __inline__ f32 distance_xy(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(*a, *b))), saved));
}

/* Returns the distance between a and b. */
static __inline__ f32 distance_xyz(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(vu0_sub_xyz(*a, *b)), vu0_ones(), acc), saved));
}

/* An attack step of the hero like the plain one, with its own lunge speeds and turn limits, and
   an animation rate that rises by 5 percent per unit of a looked up count. */
void hero_melee_attack_boosted_update(Hero *hero) {
    MeleeAttackStep *attack;
    f32 distance, gap, scale, reach, range, high, angle, turn_size, anim_rate, upgrade_scale;
    s32 should_turn, upgrade_count;

    attack = &hero_attack_timings[hero->attack_index];
    hero->target_speed = 0.0f;
    if (hero->target != 0 && hero->state_frames < 4) {
        distance = distance_xy(&hero->target->position, &hero->position);
        if (D_0021EE28 != 0) {
            distance = distance_xyz(&hero->target->position, &hero->position);
        }
        distance = distance - 0.5f;
        distance = distance > 0.0f ? distance : 0.0f;
        if (attack->kind == 0) {
            reach = 0.75f;
            range = 0.8f;
            high = 4.0f;
        } else if (attack->kind == 1) {
            reach = 0.6f;
            range = 1.7f;
            high = 4.0f;
        } else {
            reach = 1.3f;
            range = 1.7f;
            high = 1.9f;
        }
        gap = distance - reach;
        if (fabs_asm(gap) < range + 4.5f) {
            scale = ratio(gap, 0.9f);
            scale = high < scale ? high : scale;
            if (1.0f < scale) {
                hero->lunge_scale = scale;
            }
        }
    }
    switch (attack->kind) {
    case 0:
        if (hero->anim_frame < 18.0f) {
            hero->target_speed = paced(seconds_per_frame.value, 4.4f, hero->time_scale) * hero->lunge_scale;
        }
        break;
    case 1:
        if (hero->f64C != 0 || hero->anim_frame < 9.0f) {
            if (8.0f < hero->anim_frame) {
                hero->target_speed = paced(seconds_per_frame.value, 3.0f, hero->time_scale) * hero->lunge_scale;
            } else if (7.0f < hero->anim_frame) {
                hero->target_speed = paced(seconds_per_frame.value, 4.5f, hero->time_scale) * hero->lunge_scale;
            } else {
                hero->target_speed = paced(seconds_per_frame.value, 5.7f, hero->time_scale) * hero->lunge_scale;
            }
        }
        break;
    case 3:
        if (hero->f64C != 0 || hero->anim_frame < 12.0f) {
            hero->target_speed = paced(seconds_per_frame.value, 3.7f, hero->time_scale) * hero->lunge_scale;
        }
        break;
    }
    anim_rate = 1.0f;
    if (hero->moby->anim_id == 0x30 && 9.0f <= hero->anim_frame && hero->anim_frame <= 15.0f) {
        anim_rate = 0.7f;
    }
    upgrade_count = alpha_mod_installed_count(hero->inventory, 15, 1);
    if (upgrade_count != 0) {
        upgrade_scale = (f32)upgrade_count * 0.05f;
        upgrade_scale += 1.0f;
        anim_rate *= upgrade_scale;
    }
    math_approach(&hero->anim_speed, anim_rate, 0.25f);
    if (hero->has_input != 0 || hero->target != 0) {
        if (hero->gravity_mode != 0) {
            angle = hero_local_heading(hero, &hero->input_direction, 0);
        } else {
            angle = angle_sub(hero->input_yaw, hero->yaw);
        }
        turn_size = fabs_asm(angle);
        if (attack->kind == 1 && 0.0f < angle) {
            hero->anim_speed = 1.0f / (turn_size + 1.0f);
        }
        hero->target_yaw = hero->input_yaw;
        hero->target_direction = hero->input_direction;
        hero_turn_to_heading(hero, 0, paced(hero_motion_rate_scale.value, 0.05f, hero->time_scale), paced(hero_motion_rate_scale.value, 0.2f, hero->time_scale),
                      paced(seconds_per_frame.value, 16.929693f, hero->time_scale));
    } else {
        should_turn = 1;
        if ((attack->kind == 1 && hero->f64C == 0 && 7.0f < hero->anim_frame) || (attack->kind == 2 && is_online_game == 1)) {
            should_turn = 0;
        }
        if (should_turn) {
            hero_pick_lock_on_target(hero, 7.5f, 1.134464f, 0.9599311f);
        }
    }
    hero_approach_speed(hero, paced(seconds_per_frame_squared.value, 37.0f, hero->time_scale), paced(seconds_per_frame_squared.value, 28.0f, hero->time_scale));
    if (hero->has_input != 0) {
        if (hero->gravity_mode != 0) {
            hero_set_velocity_in_direction(hero, &hero->input_direction);
        } else {
            hero_set_velocity_from_speed(hero, hero->input_yaw);
        }
    } else {
        hero_set_velocity_from_speed(hero, 99999.0f);
    }
    if (hero->airborne_frames != 0) {
        hero_apply_gravity(hero, hero->velocity, &hero->f170, paced(seconds_per_frame_squared.value, 25.0f, hero->time_scale));
    } else {
        hero_apply_gravity(hero, hero->velocity, hero->velocity, paced(seconds_per_frame_squared.value, 54.0f, hero->time_scale));
    }
    hero_stop_before_drop(hero, 3.7f, 0.0f, 0.35f);
}
