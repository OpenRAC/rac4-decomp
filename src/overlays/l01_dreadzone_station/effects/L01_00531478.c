/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x70];
    s32 weapon;
    s32 timer;
    u8 pad78[0x178];
    Moby *first;
    Moby *second;
} Hero;

extern Hero scripted_scene;
extern s32 D_00222B20[2];
extern s32 D_002239D0[2];
extern u8 draw_callbacks[4];
extern f32 view_flash_intensity;
extern s32 game_frame_count;
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern vu0_q moby_get_random_surface_point(Moby *, s32);
extern s32 color_mix(s32, s32, f32);
extern void ribbon_moby_request_spawn(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, s32, s32);
extern void moby_emit_burn_effects(void *, Moby *, vu0_q, s32, f32, s32, s32);
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern void moby_scatter_points_fill(Moby *);
extern void moby_rising_spiral_spawn(Moby *);
extern void owner_sparks_update(Moby *);
extern void moby_rising_marks_update(Moby *);
extern void sparkle_points_update(Moby *);
extern void owner_sparks_draw(Moby *);

/* The glow of an object's hand, which fades from one color to another between the 100th and the 200th frame. */
#define FADING_GLOW(moby, from, to)                                                                        \
    {                                                                                                      \
        f32 part = (D_0023F600.timer - 0x64) / 100.0f;                                                     \
        func_0044EC80(D_00222B20, moby, vu0_zero_held(), 0xFFFF, 1.0f - part, func_00453C68(from, to, part), 1); \
    }

/* Runs the weapon's two hand effects: sparks while it winds up, a glow that fades, its trail and the draw callbacks. */
void func_L01_00531478(void) {
    Moby *first = scripted_scene.first;
    Moby *second = scripted_scene.second;
    s32 i;

    if ((u32)(scripted_scene.timer - 0x4C) < 0x18) {
        for (i = 0; i < 2; i++) {
            vu0_q from = moby_get_random_surface_point(second, -1);
            f32 speed = rand_range(2.0f, 5.0f);
            f32 yaw = rand_angle();
            vu0_q to = vector_from_angles(D_002239D0, speed, yaw, rand_angle());

            if (scripted_scene.weapon == 0x16) {
                ribbon_moby_request_spawn(D_00222B20, &from, &to, 0xF, 2, 0, NULL, 0, 0, 0xFF204020);
            }
            if (scripted_scene.weapon == 0x17) {
                ribbon_moby_request_spawn(D_00222B20, &from, &to, 0xF, 2, 0, NULL, 0, 0, -0x7FC0);
            }
            if (scripted_scene.weapon == 0x18) {
                ribbon_moby_request_spawn(D_00222B20, &from, &to, 0xF, 2, 0, NULL, 0, 0, 0xFF20AAFF);
            }
            if (scripted_scene.weapon == 0x19) {
                ribbon_moby_request_spawn(D_00222B20, &from, &to, 0xF, 2, 0, NULL, 0, 0, -1);
            }
        }
        if (scripted_scene.timer == 0x50) {
            moby_scatter_points_fill(second);
            view_flash_intensity = 0.6f;
        }
        if (view_flash_intensity > 0.0f) {
            view_flash_intensity -= 0.03f;
            if (view_flash_intensity < 0.0f) {
                view_flash_intensity = 0.0f;
            }
        }
        if (!(game_frame_count & 7)) {
            moby_rising_spiral_spawn(second);
        }
        if (scripted_scene.weapon == 0x16) {
            moby_emit_burn_effects(D_00222B20, first, vu0_zero_r(), 0xFFFF, 2.0f, 0xFF204020, 1);
            moby_emit_burn_effects(D_00222B20, second, vu0_zero_r(), 0xFFFF, 2.0f, 0xFF204020, 1);
        }
        if (scripted_scene.weapon == 0x17) {
            moby_emit_burn_effects(D_00222B20, first, vu0_zero_r(), 0xFFFF, 2.0f, -0x7FC0, 1);
            moby_emit_burn_effects(D_00222B20, second, vu0_zero_r(), 0xFFFF, 2.0f, -0x7FC0, 1);
        }
        if (scripted_scene.weapon == 0x18) {
            moby_emit_burn_effects(D_00222B20, first, vu0_zero_r(), 0xFFFF, 2.0f, 0xFF20AAFF, 1);
            moby_emit_burn_effects(D_00222B20, second, vu0_zero_r(), 0xFFFF, 2.0f, 0xFF20AAFF, 1);
        }
        if (scripted_scene.weapon == 0x19) {
            moby_emit_burn_effects(D_00222B20, first, vu0_zero_r(), 0xFFFF, 2.0f, -1, 1);
            moby_emit_burn_effects(D_00222B20, second, vu0_zero_r(), 0xFFFF, 2.0f, -1, 1);
        }
    }
    if (scripted_scene.timer > 0x64) {
        if (scripted_scene.weapon == 0x16) {
            FADING_GLOW(second, 0xFF204020, 0x204020);
        }
        if (scripted_scene.weapon == 0x17) {
            FADING_GLOW(second, -0x7FC0, 0xFF8040);
        }
        if (scripted_scene.weapon == 0x18) {
            FADING_GLOW(second, 0xFF20AAFF, 0x20AAFF);
        }
        if (scripted_scene.weapon == 0x19) {
            FADING_GLOW(second, -1, 0xFFFFFF);
        }
    }
    if (scripted_scene.timer > 0x50) {
        callback_list_append(draw_callbacks, sparkle_points_update, second);
    }
    owner_sparks_update(second);
    moby_rising_marks_update(second);
    callback_list_append(draw_callbacks, owner_sparks_draw, second);
}
