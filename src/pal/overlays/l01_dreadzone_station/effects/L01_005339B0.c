/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "pal/object_callback.h"
#include "pal/l01_callback_head.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Type1 Type1;
typedef struct {
    u8 pad00[0x70];
    s32 state, age;
    u8 pad78[0x1F0 - 0x78];
    Type1 *first, *second;
} Arena;

extern Arena scripted_scene;
extern s32 D_00222C20, D_00223AD0, game_frame_count;
extern f32 view_flash_intensity;
extern vu0_q moby_get_random_surface_point(Type1 *, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern void ribbon_moby_request_spawn(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, s32, s32);
extern void moby_emit_burn_effects(void *, Type1 *, vu0_q, s32, f32, s32, s32);
extern s32 color_mix_pal(s32 from, s32 to, f32 blend);
extern void moby_scatter_points_fill(Type1 *);
extern void moby_rising_spiral_spawn(Type1 *);
extern void owner_sparks_update(Type1 *);
extern void moby_rising_marks_update(Type1 *);
extern void sparkle_points_update(void *);
extern void owner_sparks_draw(void *);

/* Glow of the second object, fading out from age 84 on. One line in the listing:
 * the division gets no padding nops, which a line of its own would add. */
#define FADE(from, to) \
    { \
        vu0_q origin = vu0_zero_held(); \
        f32 t = (D_0023F700.age - 83) / 83.0f; \
        func_0044F390(&D_00222C20, second, origin, 0xFFFF, 1.0f - t, func_00454480(from, to, t), 1); \
    }

/* Emit particles and fade the second arena object during the transition. */
void func_L01_005339B0(void)
{
    Type1 *first = scripted_scene.first;
    Type1 *second = scripted_scene.second;
    s32 i;

    if ((u32)(scripted_scene.age - 63) < 20) {
        for (i = 0; i < 2; ++i) {
            vu0_q position = moby_get_random_surface_point(second, -1);
            f32 speed = rand_range(2.0f, 5.0f);
            f32 angle = rand_angle();
            vu0_q direction = vector_from_angles_pal(&D_00223AD0, speed, angle, rand_angle());
            if (scripted_scene.state == 22)
                ribbon_moby_request_spawn(&D_00222C20, &position, &direction, 12, 2, 0, NULL, 0, 0, 0xFF204020);
            if (scripted_scene.state == 23)
                ribbon_moby_request_spawn(&D_00222C20, &position, &direction, 12, 2, 0, NULL, 0, 0, 0xFFFF8040);
            if (scripted_scene.state == 24)
                ribbon_moby_request_spawn(&D_00222C20, &position, &direction, 12, 2, 0, NULL, 0, 0, 0xFF20AAFF);
            if (scripted_scene.state == 25)
                ribbon_moby_request_spawn(&D_00222C20, &position, &direction, 12, 2, 0, NULL, 0, 0, 0xFFFFFFFF);
        }
        if (scripted_scene.age == 67) {
            moby_scatter_points_fill(second);
            view_flash_intensity = 0.6f;
        }
        if (view_flash_intensity > 0.0f) {
            view_flash_intensity -= 0.03f;
            if (view_flash_intensity < 0.0f)
                view_flash_intensity = 0.0f;
        }
        if (!(game_frame_count & 7))
            moby_rising_spiral_spawn(second);
        if (scripted_scene.state == 22) {
            moby_emit_burn_effects(&D_00222C20, first, 0, 0xFFFF, 2.0f, 0xFF204020, 1);
            moby_emit_burn_effects(&D_00222C20, second, 0, 0xFFFF, 2.0f, 0xFF204020, 1);
        }
        if (scripted_scene.state == 23) {
            moby_emit_burn_effects(&D_00222C20, first, 0, 0xFFFF, 2.0f, 0xFFFF8040, 1);
            moby_emit_burn_effects(&D_00222C20, second, 0, 0xFFFF, 2.0f, 0xFFFF8040, 1);
        }
        if (scripted_scene.state == 24) {
            moby_emit_burn_effects(&D_00222C20, first, 0, 0xFFFF, 2.0f, 0xFF20AAFF, 1);
            moby_emit_burn_effects(&D_00222C20, second, 0, 0xFFFF, 2.0f, 0xFF20AAFF, 1);
        }
        if (scripted_scene.state == 25) {
            moby_emit_burn_effects(&D_00222C20, first, 0, 0xFFFF, 2.0f, 0xFFFFFFFF, 1);
            moby_emit_burn_effects(&D_00222C20, second, 0, 0xFFFF, 2.0f, 0xFFFFFFFF, 1);
        }
    }
    if (scripted_scene.age >= 84) {
        if (scripted_scene.state == 22) {
            FADE(0xFF204020, 0x204020)
        }
        if (scripted_scene.state == 23) {
            FADE(0xFFFF8040, 0xFF8040)
        }
        if (scripted_scene.state == 24) {
            FADE(0xFF20AAFF, 0x20AAFF)
        }
        if (scripted_scene.state == 25) {
            FADE(0xFFFFFFFF, 0xFFFFFF)
        }
    }
    if (scripted_scene.age >= 68)
        callback_list_append(&draw_callbacks, sparkle_points_update, second);
    owner_sparks_update(second);
    moby_rising_marks_update(second);
    callback_list_append(&draw_callbacks, owner_sparks_draw, second);
}
