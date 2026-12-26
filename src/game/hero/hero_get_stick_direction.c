#include "common.h"
#include "names/game.h"

typedef struct Hero Hero;
struct Hero {
    char _p0[0xB8];
    f32 yaw;
    char _pBC[0x538];
    s16 strafe_timer;
    u8 strafe_anim_enabled;
    u8 strafe_side;
    char _p5F8[0x1198];
    char f1790[0x10];
    f32 target_yaw;
    char _p17A4[0x33C];
    s32 view_mode;
    char weapon_pullback_velocity[0xAE8];
    s32 state;
    char _p25D0[0x89];
    u8 gravity_mode;
    char _p265A[0x8A6];
    s32 pad;
};

f32 angle_sub(f32 to, f32 from);
f32 angle_distance(f32, f32);
s32 pad_pressed_within(s32, s32, s32, s32);
s32 func_00515718(Hero *);
void hero_read_stick_movement(void *, s32, f32);
f32 hero_local_heading(Hero *, void *, s32);

/* Returns which way the stick points relative to the hero: 0 toward +90 degrees, 1 toward -90
   degrees, -1 backward and 2 otherwise. In some states a byte at 0x5F7 decides the result
   instead of the stick. */
s32 hero_get_stick_direction(Hero *hero)
{
    s32 direction = 2;
    s32 v;
    u8 forced_direction;
    f32 relative_angle;

    if (hero->strafe_timer == 0) {
        v = hero->view_mode;
        if (v != 1 || pad_pressed_within(0x28, 2, 0, hero->pad) == 0 ||
            func_00515718(hero) == v || func_00515718(hero) == 0xF) {
            goto calc;
        }
    }
    if (hero->state != 0x10) {
        forced_direction = hero->strafe_side;
        if (forced_direction == 0) {
            direction = 0;
        } else if (forced_direction == 3) {
            direction = -1;
        } else {
            direction = forced_direction == 2 ? 2 : 1;
        }
        return direction;
    }
calc:
    hero_read_stick_movement(hero, 0, 1.0f);
    if (hero->gravity_mode != 0) {
        relative_angle = hero_local_heading(hero, hero->f1790, 0);
    } else {
        relative_angle = angle_sub(hero->target_yaw, hero->yaw);
    }
    if (angle_distance(relative_angle, 3.1415927f) < 0.7853982f) {
        direction = -1;
    } else if (angle_distance(relative_angle, -1.5707964f) < 0.7853982f) {
        direction = 1;
    } else if (angle_distance(relative_angle, 1.5707964f) < 0.7853982f) {
        direction = 0;
    }
    return direction;
}
