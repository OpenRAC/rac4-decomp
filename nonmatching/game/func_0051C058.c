/* Not matching yet: SIZE ours 512 / disc 508 (tools/try_func.py func_0051C058 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "vu0.h"

typedef struct Hero {
    u8 pad0[0x130];
    vu0_q f130;
    u8 pad140[0x18];
    f32 f158;
    u8 pad15C[0x74];
    union { vu0_q f1D0; struct { u8 pad1D0[8]; f32 f1D8; } f; } u;
    u8 pad1E0[0x46];
    u8 f226;
    u8 pad227[0xA5];
    f32 f2CC;
    u8 pad2D0[0x2E];
    s16 f2FE;
    u8 pad300[0x22C4];
    f32 f25C4;
} Hero;

typedef struct Rate {
    f32 value;
} Rate;

extern Rate D_0021DDF8;
f32 func_004539F0(f32, f32);

/* Whether the hero stands on a slope that lets go of the feet. */
static __inline__ s32 on_slope(Hero *hero) {
    s32 result = 0;

    if (hero->f2FE != 0 && hero->f2CC < 0.15f && hero->f158 > 0.0f && hero->f226 != 0 && hero->u.f.f1D8 > 0.0f) {
        result = 1;
    }
    return result;
}

/* The length of a vector's x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    saved[1] = vu0_sqrt_held_x(vu0_sum_xy(vu0_mul(v, v)), &saved[0]);
    return vu0_read_x(saved[1]);
}

/* The angle between a normal and the ground plane. */
static __inline__ f32 slope_of(vu0_q normal) {
    f32 across = length_xy(normal);

    return func_004539F0(vec_z(normal), across);
}

/* Pushes the hero off a slope of 50 degrees and more: takes out the speed into it and adds a pull down. */
void func_0051C058(Hero *hero) {
    u8 sliding = on_slope(hero);

    if (sliding && func_004539F0(vec_z(hero->u.f1D0), length_xy(hero->u.f1D0)) >= 0.87266463f) {
        vu0_q away = hero->u.f1D0;
        vu0_q speed;
        f32 into;

        away = vu0_set_z(away, vu0_const_x(0));
        vu0_normalize(&away);
        speed = hero->f130;
        into = -vec_x(speed) * vec_x(away) - vec_y(speed) * vec_y(away);
        if (into > 0.0f) {
            f32 pull;

            away = vu0_scale_xyz(away, vu0_float_x(into));
            hero->f130 = vu0_add_xyz(hero->f130, away);
            pull = D_0021DDF8.value * 54.0f * hero->f25C4;
            hero->f130 = vu0_sub_z(hero->f130, vu0_float_x(pull + pull));
        }
    }
}
