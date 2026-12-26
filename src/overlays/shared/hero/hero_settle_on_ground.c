/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad000[0xA0];
    vu0_q position;
    u8 padB0[0x130 - 0xB0];
    vu0_q up;
    u8 pad140[0x160 - 0x140];
    vu0_q motion;
    u8 pad170[0x1B4 - 0x170];
    f32 f1B4;
    u8 pad1B8[0x1E0 - 0x1B8];
    vu0_q anchor;
    u8 pad1F0[0x204 - 0x1F0];
    f32 range;
    u8 pad208[0x226 - 0x208];
    u8 anchored;
    u8 pad227[0x280 - 0x227];
    vu0_q ground;
    u8 pad290[0x2C8 - 0x290];
    f32 ground_height;
    f32 gap;
    u8 pad2D0[0x2F4 - 0x2D0];
    f32 speed;
    u8 pad2F8[0x2FE - 0x2F8];
    s16 airtime;
    s32 settled;
    f32 high;
    f32 low;
    u8 pad30C[0x25C4 - 0x30C];
    f32 rate;
    u8 pad25C8[0x25CC - 0x25C8];
    s32 state;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 busy;
    u8 pad25D8[0x2659 - 0x25D8];
    u8 free_fall;
} Hero;

extern f32 hero_motion_rate_scale;
extern f32 seconds_per_frame;
extern f32 hero_get_point_height(Hero *, vu0_q *);
extern void vector_spring(vu0_q *, vu0_q *, f32 *, f32, f32, f32);
extern f32 game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* Returns the vector from one point to another. */
static __inline__ vu0_q offset(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

/* True when the hero is more than half his range from the anchor on the ground plane. */
static __inline__ s32 beyond(const Hero *hero) {
    vu0_q saved[2];
    vu0_q d = offset(hero->position, hero->anchor);
    f32 length = vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(d)), saved));

    return hero->range * 0.5f < length;
}

/* True when a is less than b. */
static __inline__ s32 below(f32 a, f32 b) {
    return a < b;
}

/* True when the height above or below the ground is within the up vector's vertical part plus
   0.01. */
static __inline__ s32 within(const Hero *hero) {
    return fabs_asm(vec_z(hero->position) - hero->ground_height) < fabs_asm(vu0_lane_z(hero->up)) + 0.01f;
}

/* True when z is below the recorded low or no low is recorded yet. */
static __inline__ s32 lowest(f32 z, f32 low) {
    return z < low || low == 0.0f;
}

/* Sets the z of a position. */
static __inline__ void set_height(vu0_q *position, f32 height) {
    vu0_q z = vu0_float_x(height);

    *position = vu0_set_z(*position, z);
}

/* Settles the hero onto the ground below him, by snapping or springing his height or position,
   and damps small up and down jitter while he rests on it. */
void hero_settle_on_ground(Hero *hero) {
    if (hero->free_fall != 0) {
        if (hero->airtime == 0 && hero->gap < 0.0f) {
            f32 gap = fabs_asm(hero->gap);
            f32 reach = fabs_asm(hero_get_point_height(hero, &hero->up)) + 0.01f;

            if (gap < reach) {
                if (hero->anchored == 0 || (u8)beyond(hero)) {
                    hero->position = hero->ground;
                    return;
                }
            }
            vector_spring(&hero->position, &hero->ground, &hero->speed, hero_motion_rate_scale * 0.05f * hero->rate,
                          hero_motion_rate_scale * 0.21f * hero->rate, seconds_per_frame * 5.0f * hero->rate);
        } else {
            hero->speed = 0.0f;
        }
        return;
    }
    if (hero->airtime == 0 && (u8)below(vec_z(hero->position), hero->ground_height)) {
        if ((u8)within(hero)) {
            if (hero->anchored == 0 || (u8)beyond(hero)) {
                hero->position = vu0_set_z(hero->position, vu0_load_x(hero->ground_height));
                goto rest;
            }
        } else {
            if (vu0_lane_z(hero->motion) < 0.0f) {
                vu0_q place = hero->position;

                place = vu0_sub_z(place, vu0_float_x(vu0_lane_z(hero->motion)));
                hero->position = place;
                place = vu0_min_z(place, vu0_float_x(hero->ground_height));
                hero->position = place;
            }
        }
        game_spring((f32 *)&hero->position + 2, &hero->speed, hero->ground_height, hero_motion_rate_scale * 0.05f * hero->rate,
                      hero_motion_rate_scale * 0.17f * hero->rate, seconds_per_frame * 5.0f * hero->rate);
    } else {
        hero->speed = 0.0f;
    }
rest:
    if ((hero->busy == 0 || hero->state == 2) && hero->f1B4 == 0.0f) {
        f32 height = vec_z(hero->position);

        if ((u8)below(hero->high, height)) {
            hero->high = height;
        } else if ((u8)lowest(height, hero->low)) {
            hero->low = vec_z(hero->position);
        } else if (hero->high - hero->low < 0.03f) {
            hero->settled = 1;
            set_height(&hero->position, hero->high);
        } else {
            hero->settled = 0;
            hero->high = 0.0f;
            hero->low = 0.0f;
        }
    } else {
        hero->settled = 0;
        hero->high = 0.0f;
        hero->low = 0.0f;
    }
}
