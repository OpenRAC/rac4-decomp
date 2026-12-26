/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x18];
    s32 end_frame;
    u8 pad1C[0x2C - 0x1C];
} HeroAttackTiming;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Target;

typedef struct {
    u8 pad0000[0x20];
    vu0_q f20;
    u8 pad0030[0xA0 - 0x30];
    vu0_q position;
    u8 pad00B0[0x130 - 0xB0];
    vu0_q velocity[2];
    vu0_q f150;
    u8 pad0160[0x2CC - 0x160];
    f32 height_above_ground;
    u8 pad02D0[0x2FE - 0x2D0];
    s16 airborne_frames;
    u8 pad0300[0x370 - 0x300];
    s32 state_frames;
    u8 pad0374[0x3BE - 0x374];
    s16 rumble_hold_timer;
    u8 pad03C0[0x430 - 0x3C0];
    u64 f430;
    u8 pad0438;
    u8 f439;
    u8 pad043A[0x64C - 0x43A];
    s32 f64C;
    u8 pad0650[0x658 - 0x650];
    f32 anim_frame;
    u8 pad065C[0x1780 - 0x65C];
    f32 target_speed;
    f32 speed;
    u8 pad1788[0x1790 - 0x1788];
    vu0_q target_direction;
    f32 target_yaw;
    u8 pad17A4[0x1810 - 0x17A4];
    vu0_q input_direction;
    u8 pad1820[0x1834 - 0x1820];
    Target *target;
    s32 has_input;
    f32 input_yaw;
    u8 pad1840[0x184C - 0x1840];
    s16 attack_index;
    u8 pad184E[2];
    f32 leap_falling;
    u8 pad1854[0x2309 - 0x1854];
    u8 f2309;
    u8 pad230A[0x25C4 - 0x230A];
    f32 time_scale;
    u8 pad25C8[0x26E4 - 0x25C8];
    s32 inventory;
    u8 pad26E8[0x2EF0 - 0x26E8];
    void *moby;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    s32 pad;
    u8 pad2F04[0x2FB0 - 0x2F04];
    f32 damage_multiplier;
} Hero;

typedef struct {
    vu0_q f0;
    u8 pad10[8];
    u8 f18;
    u8 f19;
    s16 f1A;
    u8 pad1C[0x30 - 0x1C];
} Damage;

typedef struct {
    f32 value;
} Rate;

extern HeroAttackTiming hero_attack_timings[];
extern Rate hero_motion_rate_scale;
extern Rate seconds_per_frame;
extern Rate seconds_per_frame_squared;
extern s32 D_0021EE28;
extern f32 hero_get_ground_speed(Hero *, vu0_q *);
extern void hero_approach_speed(Hero *, f32, f32);
extern void hero_set_ground_length(Hero *, vu0_q *, vu0_q *, f32);
extern void hero_turn_to_heading(Hero *, s32, f32, f32, f32);
extern void hero_pick_lock_on_target(Hero *, f32, f32, f32);
extern void hero_apply_gravity(Hero *, vu0_q *, vu0_q *, f32);
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern void damage_record_init(Damage *, void *, s32, f32, vu0_q);
extern s32 coll_sphere_mobys(vu0_q *, f32, s32, void *, Damage *);
extern s32 hero_anim_passed_frame(Hero *, f32);
extern s32 rumble_start_id(s32, s32);
extern f32 hero_get_point_height(Hero *, vu0_q *);
extern f32 math_approach(f32 *, f32, f32);
extern void hero_set_point_height(Hero *, vu0_q *, vu0_q *, f32);

/* Returns rate times factor times step. */
static __inline__ f32 paced(f32 rate, f32 factor, f32 step) {
    return rate * factor * step;
}

/* Whether the hero falls with something below. */
static __inline__ s32 is_falling(Hero *hero) {
    s32 falling = 0;

    if (vu0_lane_z(hero->f150) < 0.0f) {
        falling = hero->airborne_frames != 0;
    }
    return (u8)falling;
}

/* The hero's jump attack: a leap at the target or straight ahead, a push up at first and a hard fall after it, a hit on
 * what is below and a rumble on landing. */
void hero_jump_attack_update(Hero *hero) {
    s32 high_leap, late;
    f32 distance, rise, step;

    if (hero->f64C != 0 || hero->anim_frame < (f32)hero_attack_timings[hero->attack_index].end_frame) {
        hero->f2309 = 2;
    }
    hero->target_speed = 0.0f;
    high_leap = 0;
    if ((hero->f430 & 0xFFFF0000000000) != 0 || hero->f439 != 0 || 4.0f < hero->height_above_ground) {
        high_leap = 1;
    }
    if (hero->target != 0) {
        vu0_q away, push;

        away = vu0_sub_xyz(hero->target->position, hero->position);
        distance = hero_get_ground_speed(hero, &away);
        if ((2.0f < distance && distance < 5.0f) || high_leap) {
            hero->target_speed = paced(seconds_per_frame.value, 4.5f, hero->time_scale);
        }
        hero_approach_speed(hero, paced(seconds_per_frame_squared.value, 25.0f, hero->time_scale), paced(seconds_per_frame_squared.value, 25.0f, hero->time_scale));
        push = vu0_resize_at(&hero->f20, hero->speed);
        hero_set_ground_length(hero, hero->velocity, hero->velocity, 0.0f);
        hero->velocity[0] = vu0_add_xyz(hero->velocity[0], push);
    } else {
        if (high_leap && hero->state_frames < 0x46) {
            hero->target_speed = paced(seconds_per_frame.value, 4.5f, hero->time_scale);
        }
        hero_approach_speed(hero, paced(seconds_per_frame_squared.value, 15.0f, hero->time_scale), paced(seconds_per_frame_squared.value, 15.0f, hero->time_scale));
        hero_set_ground_length(hero, hero->velocity, hero->velocity, hero->speed);
    }
    if (hero->has_input != 0 || hero->target != 0) {
        hero->target_yaw = hero->input_yaw;
        hero->target_direction = hero->input_direction;
        hero_turn_to_heading(hero, 0, paced(hero_motion_rate_scale.value, 0.05f, hero->time_scale), paced(hero_motion_rate_scale.value, 0.2f, hero->time_scale),
                      paced(seconds_per_frame.value, 16.929693f, hero->time_scale));
    } else if (hero->anim_frame < 25.0f) {
        hero_pick_lock_on_target(hero, 8.0f, 1.0471976f, 1.0471976f);
    }
    rise = paced(seconds_per_frame.value, 7.7f, hero->time_scale);
    if (2.25f < hero->height_above_ground) {
        rise *= 0.5f;
    } else if (1.8f < hero->height_above_ground) {
        rise *= 0.7f;
    }
    step = paced(seconds_per_frame_squared.value, 150.0f, hero->time_scale);
    if (hero->f64C == 0 && 23.5f < hero->anim_frame && is_falling(hero)) {
        Damage hit;
        vu0_q point, push;

        point = hero->position;
        hero_apply_gravity(hero, &point, &point, 0.5f);
        push = vu0_resize_at(&hero->f20, 2.0f);
        damage_record_init(&hit, hero->moby, 0x800, weapon_get_level_value(hero->inventory, 1, 1, (s32)hero->damage_multiplier), push);
        hit.f0 = vu0_set_w(hit.f0, vu0_w_bits(0x45AFDF66));
        hit.f19 = 1;
        hit.f1A = 0x47;
        hit.f18 = 0;
        coll_sphere_mobys(&point, 0.4f, 0x1000, hero->moby, &hit);
    }
    if (hero_anim_passed_frame(hero, 25.7f)) {
        rumble_start_id(0x19, hero->pad);
        hero->rumble_hold_timer = 0x32;
    }
    late = 14;
    if (hero->state_frames < 9) {
        f32 up = hero_get_point_height(hero, hero->velocity);

        math_approach(&up, rise, step);
        hero_set_point_height(hero, hero->velocity, hero->velocity, up);
    } else if (hero->state_frames > late) {
        f32 lowest;

        hero_apply_gravity(hero, hero->velocity, hero->velocity, paced(seconds_per_frame_squared.value, 130.0f, hero->time_scale));
        if (hero_get_point_height(hero, hero->velocity) < 0.0f) {
            hero->leap_falling = 1.0f;
        }
        lowest = paced(seconds_per_frame.value, -37.0f, hero->time_scale);
        if (D_0021EE28 != 0) {
            lowest = paced(seconds_per_frame.value, -70.0f, hero->time_scale);
        }
        if (hero_get_point_height(hero, hero->velocity) < lowest) {
            hero_set_point_height(hero, hero->velocity, hero->velocity, lowest);
        }
    }
}
