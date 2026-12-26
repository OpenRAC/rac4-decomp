/* cflags: -mvu0-use-vf0-vf2 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
extern void eruption_dust_place_points(u8 *);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_00474368(void *, s32, s32);
extern s32 rand_below_pal(s32);
extern void eruption_sparks_spawn(u8 *, void *);
extern void eruption_debris_throw(u8 *, void *);
extern void eruption_smoke_spawn_jittered(u8 *, void *, s32, s32, s32, void *, f32, f32, f32, f32, f32, f32, f32);
extern s32 timer_tick_pal(void *);
extern void matrix_get_euler_angles_pal(vu0_q *, vu0_q *);
extern void moby_delete_pal(void *);
s32 eruption_vent_state_frames = 15;
s32 eruption_burst_state_frames = 10;
s32 eruption_debris_throw_odds = 8;
s32 eruption_burst_smoke_odds = 2;
f32 eruption_vent_smoke_speed = 0.3f;
f32 eruption_vent_smoke_start_size = 0.6f;
f32 eruption_vent_smoke_end_size = 1.5f;
f32 eruption_vent_smoke_speed_spread = 1.4f;
f32 eruption_vent_smoke_gravity_scale = 0.7f;
f32 eruption_burst_smoke_speed = 0.3f;
f32 eruption_burst_smoke_start_size = 0.8f;
f32 eruption_burst_smoke_end_size = 0.5f;
f32 eruption_burst_smoke_speed_spread = 1.8f;
extern vu0_q D_L00_00222390;

/* Runs one eruption effect: emits dust while it rises, then bursts and removes itself. */
void eruption_effect_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    vu0_q tint;
    u8 *timer;

    switch (moby[0x20]) {
    case 0:
        eruption_dust_place_points(moby); tint = D_L00_00222390;
        explosion_spawn(*(vu0_q *)(moby + 0x10), 0, 0x14, 2, 0xA, 0x14, 0, 2,
                      0.45f, 0.0f, *(f32 *)(vars + 0xC0), 5.0f,
                      0, 1, 0, 0, 1, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                      0x280000FF, 0x3064FF, 0, 0, 0, tint);
        func_00474368(moby, 1, -1);
        *(s32 *)(vars + 0xB0) = (eruption_vent_state_frames * 5 + 2) / 6;
        break;
    case 1: {
        s32 j;
        u8 *point;
        j = 0;
        timer = vars + 0xB0;
        point = vars + 0x20;
        for (; j < 8; j++, point += 0x10) {
            f32 rate, scale;
            if (j < 3 && !rand_below_pal(eruption_debris_throw_odds) && !rand_below_pal(2)) {
                eruption_sparks_spawn(moby, point);
                eruption_debris_throw(moby, point);
            }
            rate = eruption_vent_smoke_end_size;
            scale = 2.0f;
            if (vars[0xBE]) {
                rate *= 0.7f;
                scale = 0.5f;
            }
            if (!(*(s32 *)(vars + 0xB4) & 8) && !rand_below_pal(2)) {
                eruption_smoke_spawn_jittered(moby, point, *(s16 *)(vars + 0xAC), 2, 3, vars, eruption_vent_smoke_speed, eruption_vent_smoke_start_size, rate, scale, 0.8f,
                              *(f32 *)(vars + 0xA8) * eruption_vent_smoke_gravity_scale, eruption_vent_smoke_speed_spread);
            }
        }
        if (timer_tick_pal(timer)) {
            func_00474368(moby, 2, -1);
            *(s32 *)(vars + 0xB0) = (eruption_burst_state_frames * 5 + 2) / 6;
        }
        break;
    }
    case 2: {
        s32 i;
        f32 rate;
        if (*(s32 *)(vars + 0xB0) > (eruption_burst_state_frames * 5 + 2) / 6 - 4) {
            vu0_q a[4];
            vu0_q e, second;
            vu0_q *m = a;
            m[2] = *(vu0_q *)vars;
            m[0] = *(vu0_q *)(vars + 0x10);
            second = *(vu0_q *)vars;
            m[1] = vu0_cross_xyz(*(vu0_q *)(vars + 0x10), second, *(vu0_q *)(vars + 0x10));
            qzero(&m[3]);
            matrix_get_euler_angles_pal(m, &e);
        }
        rate = eruption_burst_smoke_end_size;
        if (vars[0xBE]) {
            rate *= 1.35f;
        }
        timer = vars + 0xB0;
        for (i = 7; i >= 0; i--) {
            if (!rand_below_pal(eruption_burst_smoke_odds)) {
                if (rand_below_pal(2)) {
                    eruption_smoke_spawn_jittered(moby, moby + 0x10, *(s16 *)(vars + 0xAE), 2, 3, vars, eruption_burst_smoke_speed, eruption_burst_smoke_start_size, rate, 0.25f,
                                  *(f32 *)(vars + 0xA4), *(f32 *)(vars + 0xA8), eruption_burst_smoke_speed_spread);
                } else {
                    eruption_smoke_spawn_jittered(moby, moby + 0x10, *(s16 *)(vars + 0xAE), 2, 3, vars, eruption_burst_smoke_speed, eruption_burst_smoke_start_size, rate, 0.5f,
                                  *(f32 *)(vars + 0xA4) * 0.75f, *(f32 *)(vars + 0xA8), eruption_burst_smoke_speed_spread);
                }
            }
        }
        if (timer_tick_pal(timer)) {
            func_00474368(moby, 4, -1);
        }
        break;
    }
    case 3:
        break;
    case 4:
        moby_delete_pal(moby);
        break;
    }
}
