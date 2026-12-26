/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct Hero {
    u8 pad0[0x130];
    vu0_q velocity;
    u8 pad140[0x10];
    vu0_q f150;
    u8 pad160[0x70];
    union { vu0_q f1D0; struct { u8 pad1D0[8]; f32 f1D8; } f; } u;
    u8 pad1E0[0x46];
    u8 f226;
    u8 pad227[0xA5];
    f32 height_above_ground;
    u8 pad2D0[0x2E];
    s16 airborne_frames;
    u8 pad300[0x22C4];
    f32 time_scale;
} Hero;

typedef struct Rate {
    f32 value;
} Rate;

extern Rate seconds_per_frame_squared;
f32 math_atan2(f32, f32);

/* Sets a vector's z. */
static __inline__ void set_z(vu0_q *v, u32 z) {
    *v = vu0_set_z(*v, vu0_const_x(z));
}

/* Whether the hero stands on a slope that lets go of the feet. */
static __inline__ s32 on_slope(Hero *hero) {
    s32 result = 0;

    if (hero->airborne_frames != 0 && hero->height_above_ground < 0.15f && vu0_lane_z(hero->f150) > 0.0f && hero->f226 != 0 && hero->u.f.f1D8 > 0.0f) {
        result = 1;
    }
    return result;
}

/* The length of a vector's x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Pushes the hero off a slope of 50 degrees and more: takes out the speed into it and adds a pull down. */
void hero_slide_off_steep_slope(Hero *hero) {
    u8 sliding = on_slope(hero);

    if (sliding && math_atan2(vec_z(hero->u.f1D0), length_xy(hero->u.f1D0)) >= 0.87266463f) {
        vu0_q away = hero->u.f1D0;
        vu0_q speed;
        f32 into;

        set_z(&away, 0);
        vu0_normalize(&away);
        speed = hero->velocity;
        into = -vec_x(speed) * vec_x(away) - vec_y(speed) * vec_y(away);
        if (into > 0.0f) {
            f32 pull;

            away = vu0_scale_xyz(away, vu0_float_x(into));
            hero->velocity = vu0_add_xyz(hero->velocity, away);
            pull = seconds_per_frame_squared.value * 54.0f * hero->time_scale;
            hero->velocity = vu0_sub_z(hero->velocity, vu0_float_x(pull + pull));
        }
    }
}
