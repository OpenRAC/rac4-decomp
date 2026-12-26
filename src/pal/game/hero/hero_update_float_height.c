/* cflags: -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x2E0 - 0xB0];
    f32 target_height;
    u8 pad2E4[0x370 - 0x2E4];
    s32 state_timer;
    u8 pad374[0x1C40 - 0x374];
    f32 bob;
    f32 bob_velocity;
    u8 pad1C48[4];
    f32 z;
    f32 z_velocity;
    u8 pad1C54[0x1E3C - 0x1C54];
    f32 spring_velocity;
    u8 pad1E40[0x25C4 - 0x1E40];
    f32 scale;
    u8 pad25C8[4];
    s32 state;
    u8 pad25D0[0x25DC - 0x25D0];
    s32 prev;
    u8 pad25E0[0x25E8 - 0x25E0];
    s32 prev2;
} Hero;

extern f32 frame_time_scale;
extern f32 hero_motion_rate_scale;
extern f32 seconds_per_frame;
extern f32 game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 func_00476080(f32 *, f32, f32);

/* value held at or below upper. */
static __inline__ f32 clamp_above(f32 value, f32 upper) {
    value = upper < value ? upper : value;
    return value;
}

static __inline__ void limit_above(f32 *value, f32 upper) {
    *value = clamp_above(*value, upper);
}

/* Updates the height of a hero floating on water, with its bobbing. */
void hero_update_float_height(Hero *hero) {
    if (hero->state_timer > 8 || hero->bob < 0.0f || hero->prev == 0x11 || hero->prev2 == 0x11 || hero->state == 0x99) {
        if (hero->state == 0x35) {
            {
                f32 k = hero_motion_rate_scale;
                f32 sc;
                f32 a = k * 0.03f;
                f32 d = k * 0.3f;
                f32 l = seconds_per_frame * 1.5f;
                sc = hero->scale;
                game_spring(&hero->bob, &hero->spring_velocity, 0.0f, a * sc, d * sc, l * sc);
            }
            hero->bob_velocity = 0.0f;
        } else {
            {
                f32 a = hero_motion_rate_scale * 0.005f;
                f32 b = frame_time_scale * 0.045f;
                f32 sc = hero->scale;
                hero->bob_velocity -= a * sc * hero->bob + b * sc * hero->bob_velocity;
            }
            if (fabs_asm(hero->bob) < 0.001f && hero->bob_velocity < 0.0001f) {
                hero->bob_velocity = 0.0f;
            }
        }
    }
    hero->bob += hero->bob_velocity;
    if (hero->state == 0x35 && 0.0f < hero->bob) {
        limit_above(&hero->bob_velocity, 0.0f);
        {
            f32 t = seconds_per_frame * 0.7f;
            t *= hero->scale;
            func_00476080(&hero->bob, 0.0f, t);
        }
    }
    if (hero->state != 0x7E && hero->state != 0x99) {
        {
            f32 k = hero_motion_rate_scale;
            f32 sc;
            f32 a = k * 0.027f;
            f32 d = k * 0.3f;
            sc = hero->scale;
            game_spring(&hero->z, &hero->z_velocity, hero->target_height, a * sc, d * sc, 0.0f);
        }
    }
    hero->pos = vu0_set_zf(hero->pos, hero->z + -0.12f + hero->bob);
}
