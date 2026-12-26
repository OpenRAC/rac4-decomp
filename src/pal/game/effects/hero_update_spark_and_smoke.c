/* cflags: -mvu0-use-vf0-vf3 -ffast-math -mno-split-addresses -fno-gcse @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern f32 seconds_per_frame;
extern f32 seconds_per_frame_squared;
extern f32 D_00222010[];
extern s32 timer_tick_short(s16 *);
extern f32 angle_add_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern void particle_spawn_falling_drop(vu0_q *, vu0_q *, s32, f32, f32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern u8 *particle_spawn_smoke_puff(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);

/* Runs the hero's two effect timers: a falling spark, then a burst of orange smoke puffs that fades. velocity is read before
 * it is set, as on the disc: only its w is left, and that is set next. */
void hero_update_spark_and_smoke(u8 *hero) {
    vu0_q position;
    vu0_q velocity;
    f32 angle, radius, fade, alpha, r1, r2;
    f32 thousand, duration;
    s32 color, a, b, i;
    s32 intensity;
    f32 sc[2];
    f32 wk;
    vu0_q puff_pos;
    vu0_q puff_vel;
    vu0_q *pp;
    vu0_q *pv;
    vu0_q *first;
    if (timer_tick_short((s16 *)(hero + 0x1D8E))) {
        first = &position;
        position = *(vu0_q *)(hero + 0xA0);
        angle = angle_add_pal(*(f32 *)(hero + 0xB8), 1.5707964f);
        {
            f32 d = seconds_per_frame;
            {
                f32 lo = d * 0.2f;
                f32 hi = d * 0.7f;
                radius = rand_range_signed_pal(lo * *(f32 *)(hero + 0x25C4), hi * *(f32 *)(hero + 0x25C4));
            }
        }
        wk = seconds_per_frame_squared * -8.0f;
        {
            s32 vf15;
            vu0_sin_cos(angle, sc, vf15);
        }
        {
            f32 y = sc[1] * radius;
            f32 x = sc[0] * radius;
            f32 w = wk * *(f32 *)(hero + 0x25C4);
            u64 zw = vu0_pair_const(0, 0);
            vu0_q v = vu0_pack(vu0_pair_floats(y, x), zw);
            velocity = vu0_set_xyz(velocity, v);
            velocity = vu0_set_w(velocity, vu0_w_float(w));
        }
        particle_spawn_falling_drop(first, &velocity, 0, -1.0f, 0.0f);
        *(s16 *)(hero + 0x1D8E) = rand_int_pal(2, 3);
    }
    if (timer_tick_short((s16 *)(hero + 0x1D8C))) {
        duration = 33.0f;
        fade = (f32)(33 - *(s32 *)(hero + 0x370)) / duration;
        fade = fade < 1.0f ? fade : 1.0f;
        fade = fade > 0.0f ? fade : 0.0f;
        intensity = (s32)(fade * 240.0f);
        if (intensity > 160) intensity = 160;
        if (intensity < 32) intensity = 32;
        color = (intensity << 24) | 0xC0F0;
        thousand = 1000.0f;
        pp = &puff_pos;
        pv = &puff_vel;
        for (i = 56; i >= 0; i--) {
            a = (s32)(rand_range_pal(4200.0f, 7350.0f) / thousand);
            b = (s32)(rand_range_pal(21000.0f, 31500.001953125f) / thousand);
            {
                f32 d = seconds_per_frame;
                f32 lo = d * 0.15f;
                f32 hi = d * 0.57f;
                alpha = rand_range_pal(lo * *(f32 *)(hero + 0x25C4), hi * *(f32 *)(hero + 0x25C4));
            }
            puff_pos = *(vu0_q *)(hero + 0xA0);
            r1 = rand_angle_pal();
            r2 = rand_angle_pal();
            puff_vel = vector_from_angles_pal(D_00222010, alpha, r1, r2);
            particle_spawn_smoke_puff(pp, pv, color, 0x70F0, 33, a, b, 1);
        }
        *(s16 *)(hero + 0x1D8C) = rand_int_pal(2, 6);
    }
}
