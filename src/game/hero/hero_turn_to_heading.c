/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct Hero {
    u8 pad0[0xB8];
    u8 yaw[0x17A0 - 0xB8];
    f32 heading;
    u8 turn_rate[4];
    f32 angle_left;
    u8 pad17AC[0x1AE0 - 0x17AC];
    s32 f1AE0;
    u8 pad1AE4[0x2318 - 0x1AE4];
    s32 held_item;
    u8 pad231C[0x25C4 - 0x231C];
    f32 scale;
    u8 pad25C8[4];
    s32 state;
    u8 pad25D0[0x2659 - 0x25D0];
    u8 f2659;
    u8 f265A;
    u8 pad265B[0x2F00 - 0x265B];
    s32 pad;
} Hero;

extern f32 angle_spring_step(void *, void *, f32, f32, f32, f32, s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void hero_spring_yaw_to_stick(Hero *, f32, f32, f32, s32);
extern f32 hero_motion_rate_scale;
extern f32 seconds_per_frame;

/* Springs the hero's yaw toward the wanted heading with the given gain, damping and rate cap and
   stores the angle left. Strafing raises the gain and cap to a minimum; a tilted frame goes
   through `hero_spring_yaw_to_stick`. */
void hero_turn_to_heading(Hero *hero, s32 direction, f32 gain, f32 damping, f32 max_rate) {
    f32 t0;
    f32 t1;

    if (hero->state != 0x3F && hero->f1AE0 != 0
        && (hero->f265A != 0 || pad_pressed_within(0x28, 2, 0, hero->pad) != 0)
        && hero->held_item != 1) {
        t0 = hero_motion_rate_scale * 0.2f;
        t1 = seconds_per_frame * 52.359879f;
        t0 = t0 * hero->scale;
        t1 = t1 * hero->scale;
        gain = (t0 > gain) ? t0 : gain;
        max_rate = (t1 > max_rate) ? t1 : max_rate;
    }
    if (hero->f2659 != 0) {
        hero_spring_yaw_to_stick(hero, gain, damping, max_rate, direction);
        return;
    }
    hero->angle_left = angle_spring_step(hero->yaw, hero->turn_rate, hero->heading, gain, damping, max_rate, direction);
}
