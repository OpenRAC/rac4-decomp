/* cflags: -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby {
    u8 _p0[0x54];
    u8 anim_id;
} Moby;

typedef struct Hero {
    u8 _p0[0x218];
    f32 wall_distance;
    u8 _p21C[0x228 - 0x21C];
    f32 f228;
    f32 f22C;
    s32 f230;
    u8 _p234[0x3B4 - 0x234];
    s32 frames_since_aim;
    u8 _p3B8[0x3CA - 0x3B8];
    s16 idle_event_cooldown;
    u8 _p3CC[0x934 - 0x3CC];
    f32 waist_pitch;
    f32 waist_yaw;
    u8 _p93C[0x974 - 0x93C];
    f32 waist_stiffness;
    f32 waist_damping;
    u8 _p97C[0xA94 - 0x97C];
    f32 neck_pitch;
    f32 neck_yaw;
    u8 _pA9C[0xAD4 - 0xA9C];
    f32 neck_stiffness;
    f32 neck_damping;
    u8 _pADC[0x1848 - 0xADC];
    s32 gun_target;
    u8 _p184C[0x1864 - 0x184C];
    f32 look_pitch;
    f32 look_yaw;
    u8 _p186C[0x1870 - 0x186C];
    s32 look_timer;
    f32 look_stiffness;
    f32 look_damping;
    u8 _p187C[0x2314 - 0x187C];
    s32 weapon_equip_state;
    s32 weapon_id;
    u8 _p231C[0x25C4 - 0x231C];
    f32 time_scale;
    u8 _p25C8[0x25CC - 0x25C8];
    s32 state;
    u8 _p25D0[0x265A - 0x25D0];
    u8 is_firing;
    u8 _p265B[0x2DEC - 0x265B];
    s32 look_target;
    u8 _p2DF0[0x2EF0 - 0x2DF0];
    Moby *moby;
} Hero;

typedef struct Step {
    f32 v;
} Step;

extern Step hero_motion_rate_scale;

extern void func_00515B28(Hero *);
extern s32 rand_int_pal(s32, s32);
extern s32 timer_tick_pal(s32 *);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 lerp_float_pal(f32, f32, f32);

static inline void neck_gains(Hero *p, f32 stiffness, f32 damping)
{
    f32 x = hero_motion_rate_scale.v * stiffness * p->time_scale;
    f32 y = hero_motion_rate_scale.v * damping * p->time_scale;

    p->neck_stiffness = x;
    p->neck_damping = y;
}

static inline void waist_gains(Hero *p, f32 stiffness, f32 damping)
{
    f32 x = hero_motion_rate_scale.v * stiffness * p->time_scale;
    f32 y = hero_motion_rate_scale.v * damping * p->time_scale;

    p->waist_stiffness = x;
    p->waist_damping = y;
}

static inline s32 item_in_hand(Hero *p)
{
    s32 item = -1;

    if (p->weapon_equip_state == 2) {
        item = p->weapon_id;
    }
    return item;
}

static inline f32 radians(f32 degrees)
{
    return degrees * 0.0174532924f;
}

static inline f32 low_of(f32 a, f32 b)
{
    return a > b ? b : a;
}

static inline f32 high_of(f32 a, f32 b)
{
    return a < b ? b : a;
}

/* Turns the hero's head and waist on their springs after 17 frames: resets them while +0x265A or
 * +0x1848 is set, looks up at a wall close ahead, else glances at random targets and times. */
void hero_update_head_look(Hero *hero)
{
    f32 pitch;
    f32 max_pitch;
    f32 turn;
    f32 clamped_yaw;
    f32 clamped_pitch;
    f32 random_fraction;
    s32 turn_waist;
    s32 timer;

    if (hero->frames_since_aim < 17) {
        return;
    }
    if (hero->is_firing != 0 || hero->gun_target != 0) {
        func_00515B28(hero);
        neck_gains(hero, 0.03f, 0.2f);
        waist_gains(hero, 0.03f, 0.2f);
        hero->look_timer = rand_int_pal(75, 100);
        hero->idle_event_cooldown = rand_int_pal(75, 100);
        return;
    }
    if (hero->f230 != 0 && hero->f228 > 1.4f && hero->wall_distance > 1.0f) {
        turn = radians(hero->f228 * 1.5f);
        pitch = 0.191986218f;
        pitch += turn;
        pitch = low_of(pitch, 0.471238881f);
        max_pitch = (1.0f - hero->f22C) * 35.0f;
        max_pitch *= 0.0174532924f;
        pitch = low_of(pitch, max_pitch);
        neck_gains(hero, 0.015f, 0.3f);
        hero->neck_pitch = pitch;
        waist_gains(hero, 0.008f, 0.3f);
        hero->waist_pitch = pitch * 0.699999988f;
        return;
    }
    turn_waist = 1;
    if (item_in_hand(hero) == 2) {
        turn_waist = 0;
    }
    if (hero->state != 0) {
        return;
    }
    if (!(hero->moby->anim_id < 3 || hero->moby->anim_id == 0x18)) {
        return;
    }
    if (hero->look_target != 0) {
        return;
    }
    if (hero->moby->anim_id == 1 || hero->moby->anim_id == 2) {
        hero->look_timer = rand_int_pal(33, 58);
    }
    if (timer_tick_pal(&hero->look_timer)) {
        hero->look_pitch = -rand_range_pal(-0.157079637f, 0.436332315f);
        if (hero->wall_distance < 1.5f) {
            hero->look_yaw = rand_range_signed_pal(0.872664630f, 1.22173047f);
        } else {
            hero->look_yaw = rand_range_signed_pal(0.349065840f, 0.994837642f);
        }
        random_fraction = rand_range_pal(0.0f, 1.0f);
        hero->look_stiffness = lerp_float_pal(0.015f, 0.007f, random_fraction);
        hero->look_damping = lerp_float_pal(0.29f, 0.3f, random_fraction);
        timer = rand_int_pal(75, 167);
        random_fraction *= 67.0f;
        hero->look_timer = timer + (s32)random_fraction;
    }
    if (hero->moby->anim_id == 1 || hero->moby->anim_id == 2) {
        clamped_yaw = low_of(hero->look_yaw, 0.349065840f);
        clamped_pitch = low_of(hero->look_pitch, 0.261799395f);
        clamped_yaw = high_of(clamped_yaw, -0.349065840f);
        clamped_pitch = high_of(clamped_pitch, 0.0f);
        hero->look_yaw = clamped_yaw;
        hero->look_pitch = clamped_pitch;
    }
    hero->neck_stiffness = hero->look_stiffness;
    hero->neck_damping = hero->look_damping;
    hero->neck_yaw = hero->look_yaw;
    hero->neck_pitch = hero->look_pitch;
    if (turn_waist) {
        waist_gains(hero, 0.008f, 0.3f);
        hero->waist_yaw = hero->look_yaw * 0.519999981f;
        hero->waist_pitch = hero->look_pitch * 0.550000012f;
    }
}
