/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
} Surface;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x150 - 0xB0];
    vu0_q f150;
    u8 pad160[0x280 - 0x160];
    vu0_q f280;
    u8 pad290[0x2CC - 0x290];
    f32 f2CC;
    u8 pad2D0[0x2E4 - 0x2D0];
    f32 f2E4;
    u8 pad2E8[0x350 - 0x2E8];
    vu0_q f350;
    s32 f360;
    u8 pad364[0x1940 - 0x364];
    vu0_q f1940;
    vu0_q f1950;
    u8 pad1960[0x10];
    vu0_q f1970[3];
    u8 pad19A0[0x19D0 - 0x19A0];
    f32 f19D0;
    u8 pad19D4[0x1A58 - 0x19D4];
    Surface *f1A58;
    u8 pad1A5C[0x1AE0 - 0x1A5C];
    s32 f1AE0;
    u8 pad1AE4[0x1AFC - 0x1AE4];
    f32 f1AFC;
    f32 f1B00;
    s32 f1B04;
    u8 pad1B08[0x25C4 - 0x1B08];
    f32 f25C4;
    u8 pad25C8[4];
    s32 f25CC;
    u8 pad25D0[4];
    s32 f25D4;
    u8 pad25D8[0x2ECD - 0x25D8];
    u8 f2ECD;
} Hero;

extern f32 seconds_per_frame;
extern f32 seconds_per_frame_squared;
extern void func_00525DE8(Hero *, vu0_q *, vu0_q *, f32);
extern f32 func_00525D80(Hero *, vu0_q *);
extern f32 math_approach_accel(f32 *pos, f32 *vel, f32 target, f32 step, f32 accel, f32 max_speed);

/* How far above the ground the hero is held (see func_00525650). */
static __inline__ f32 height_for(Hero *hero)
{
    f32 height;

    if (hero->f1AE0 == 1) {
        return 2.0f;
    }
    if (((hero->f25CC == 4 || hero->f25CC == 21) && hero->f1AE0 == 2) || hero->f2ECD) {
        height = 0.6f;
    } else {
        height = 1.15f;
    }
    if (hero->f25D4 == 3) {
        height = 1.75f;
    }
    return height;
}

static __inline__ s32 is_flat(vu0_q v)
{
    s32 r = 1;

    if (!(__builtin_fabsf(vec_x(v) + vec_y(v)) < __builtin_fabsf(vec_z(v)))) {
        r = 0;
    }
    return r ^ 1;
}

static __inline__ f32 apart(vu0_q a, vu0_q b)
{
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(b, a);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(d, d), vu0_ones()), saved));
}

/* Moves the place the hero is held at towards the height for what the hero is doing. */
static __inline__ void move_by(vu0_q *v, vu0_q by)
{
    *v = vu0_add_xyz(*v, by);
}

void func_00526448(Hero *hero)
{
    f32 accel;
    f32 speed;
    f32 height;
    vu0_q up;

    if (hero->f1AFC == 0.0f) {
        hero->f1AFC = 1.15f;
    }
    accel = seconds_per_frame_squared * 32.0f * hero->f25C4;
    speed = seconds_per_frame * 64.0f * hero->f25C4;
    height = height_for(hero);
    hero->f1940 = hero->f150;
    if (hero->f1AE0 == 1) {
        if (hero->f25D4 == 4 && hero->f25CC != 0x83 && hero->f25CC != 0x1B) {
            if (hero->f2CC < 3.5f && hero->f1B04 == 0) {
                if (hero->f360 == 0 || is_flat(hero->f350)) {
                    func_00525DE8(hero, &hero->f1940, &hero->f150, 0.0f);
                    hero->f1AFC -= func_00525D80(hero, &hero->f150);
                    height = apart(hero->position, hero->f280);
                    if (height > 1.0f) {
                        height = hero->f2CC;
                    }
                    height = 2.0f - height;
                }
            } else {
                hero->f1B04 = 1;
            }
        } else {
            hero->f1B04 = 0;
        }
    }
    math_approach_accel(&hero->f1AFC, &hero->f1B00, height, accel, accel, speed);
    up = vu0_resize_copy(hero->f1A58->f20, hero->f1AFC);
    hero->f1950 = up;
    move_by(&hero->f1950, hero->position);
    if (hero->f25D4 == 0x19 || hero->f25CC == 0x69) {
        hero->f1950 = vu0_max_z(hero->f1950, vu0_float_x(hero->f2E4 + 0.75f));
    }
    if (hero->f19D0 > 0.0f) {
        f32 angle = hero->f19D0;
        f32 part = angle / 1.5707964f * 0.45f;
        f32 pair[2];
        s32 vf15;
        vu0_q offset;

        vu0_sin_cos(angle, pair, vf15);
        offset = vu0_join(vu0_z_and_zero(pair[1]), vu0_z_and_zero(pair[0]));
        offset = vu0_scale_xyz(offset, vu0_float_x(part));
        hero->f1950 = vu0_add_xyz(hero->f1950, vu0_turn(offset, hero->f1970));
    }
}
