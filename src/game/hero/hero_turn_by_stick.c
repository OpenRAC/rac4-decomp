/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct Hero {
    u8 pad0[0x1C8F];
    u8 f1C8F;
    u8 pad1C90[0x2314 - 0x1C90];
    s32 f2314;
    s32 held_item;
    u8 pad231C[0x25C4 - 0x231C];
    f32 scale;
    u8 pad25C8[0x265A - 0x25C8];
    u8 f265A;
    u8 pad265B[0x2E08 - 0x265B];
    f32 stick_length;
} Hero;

extern void hero_turn_to_heading(Hero *arg0, s32 arg1, f32 a, f32 b, f32 c);
extern f32 hero_motion_rate_scale;
extern f32 seconds_per_frame;

/* The item in the first slot when the word at 0x2314 is 2, else -1. */
static inline s32 func_0051BC70_state(Hero *hero) {
    if (hero->f2314 == 2) {
        return hero->held_item;
    }
    return -1;
}

/* Picks the turn gain, damping and rate cap from how far the stick is pushed, the byte at 0x1C8F
   and the held item, then turns the hero to the wanted heading. */
void hero_turn_by_stick(Hero *hero) {
    f32 gain;
    f32 damping;
    f32 max_rate;
    s32 item;
    f32 stick;
    f32 tb;

    stick = hero->stick_length;
    if (stick == 1.0f) {
        f32 t0;

        t0 = hero_motion_rate_scale * 0.022f;
        gain = t0 * hero->scale;
    } else {
        f32 t0;
        f32 t1;
        f32 t2;
        f32 hi;
        f32 lo;

        t0 = hero_motion_rate_scale * 0.02f;
        t1 = hero_motion_rate_scale * 0.022f;
        t2 = hero_motion_rate_scale * 0.01f;
        t0 = t0 * hero->scale;
        hi = t1 * hero->scale;
        lo = t2 * hero->scale;
        gain = t0 * stick;
        gain = (hi < gain) ? hi : gain;
        gain = (lo > gain) ? lo : gain;
    }
    if (hero->stick_length == 1.0f) {
        f32 t0;

        t0 = seconds_per_frame * 5.5850534f;
        max_rate = t0 * hero->scale;
    } else {
        f32 t0;
        f32 t1;
        f32 t2;
        f32 hi;
        f32 lo;

        t0 = seconds_per_frame * 3.8397243f;
        t1 = seconds_per_frame * 5.5850534f;
        t2 = seconds_per_frame * 1.9198622f;
        t0 = t0 * hero->scale;
        hi = t1 * hero->scale;
        lo = t2 * hero->scale;
        max_rate = t0 * stick;
        max_rate = (hi < max_rate) ? hi : max_rate;
        max_rate = (lo > max_rate) ? lo : max_rate;
    }
    tb = hero_motion_rate_scale * 0.27f;
    damping = tb * hero->scale;
    if (hero->f1C8F != 0) {
        f32 t0;
        f32 t1;

        t0 = hero_motion_rate_scale * 0.035f;
        t1 = seconds_per_frame * 11.693706f;
        gain = t0 * hero->scale;
        max_rate = t1 * hero->scale;
    }
    item = func_0051BC70_state(hero);
    if (item == 2 && hero->f265A != 0 && hero->f1C8F == 0) {
        if (stick > 0.95f) {
            f32 t0;
            f32 t1;
            f32 t2;

            t0 = hero_motion_rate_scale * 0.017f;
            t1 = hero_motion_rate_scale * 0.18f;
            t2 = seconds_per_frame * 8.726646f;
            gain = t0 * hero->scale;
            damping = t1 * hero->scale;
            max_rate = t2 * hero->scale;
        } else {
            f32 t0;
            f32 t1;
            f32 t2;

            t0 = hero_motion_rate_scale * 0.009f;
            t2 = seconds_per_frame * 4.712389f;
            t1 = hero_motion_rate_scale * 0.15f;
            t0 = t0 * hero->scale;
            t2 = t2 * hero->scale;
            damping = t1 * hero->scale;
            gain = t0 * stick;
            max_rate = t2 * stick;
        }
    }
    hero_turn_to_heading(hero, 0, gain, damping, max_rate);
}
