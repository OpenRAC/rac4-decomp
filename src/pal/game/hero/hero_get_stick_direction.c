#include "common.h"
#include "names/pal/game.h"
typedef struct Player {
    u8 p0[0xB8];
    f32 angle;
    u8 pBC[0x5F4 - 0xBC];
    s16 grounded;
    u8 p5F6;
    u8 direction;
    u8 p5F8[0x1790 - 0x5F8];
    f32 target[4];
    f32 targetAngle;
    u8 p17A4[0x1AE0 - 0x17A4];
    s32 mode;
    u8 p1AE4[0x25CC - 0x1AE4];
    s32 action;
    u8 p25D0[0x2659 - 0x25D0];
    u8 relative;
    u8 p265A[0x2F00 - 0x265A];
    void *controller;
} Player;
extern s32 pad_pressed_within(u32, s32, s32 *, void *);
extern s32 hero_get_held_weapon_id(Player *);
extern void hero_read_stick_movement(Player *, s32, f32);
extern f32 hero_local_heading(Player *, const f32 *, s32);
extern f32 angle_sub_pal(f32, f32);
extern f32 angle_distance(f32, f32);
/* Returns which way the stick points relative to the hero: 0 toward +90 degrees, 1 toward -90
   degrees, -1 backward and 2 otherwise. In some states a byte at 0x5F7 decides the result
   instead of the stick. */
s32 hero_get_stick_direction(Player *hero)
{
    s32 result = 2;
    f32 angle;
    if (hero->grounded == 0) {
        if (hero->mode != 1 || !pad_pressed_within(0x28, 2, NULL, hero->controller) || hero_get_held_weapon_id(hero) == 1 || hero_get_held_weapon_id(hero) == 15)
            goto from_angle;
    }
    if (hero->action == 16)
        goto from_angle;
    if (hero->direction == 0)
        result = 0;
    else if (hero->direction == 3)
        result = -1;
    else
        result = hero->direction == 2 ? 2 : 1;
    goto done;
from_angle:
    hero_read_stick_movement(hero, 0, 1.0f);
    if (hero->relative)
        angle = hero_local_heading(hero, hero->target, 0);
    else
        angle = angle_sub_pal(hero->targetAngle, hero->angle);
    if (angle_distance(angle, 3.1415927410125732f) < 0.7853981852531433f)
        result = -1;
    else if (angle_distance(angle, -1.5707963705062866f) < 0.7853981852531433f)
        result = 1;
    else if (angle_distance(angle, 1.5707963705062866f) < 0.7853981852531433f)
        result = 0;
done:
    return result;
}
