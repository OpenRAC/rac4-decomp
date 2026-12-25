/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "pal/object_callback.h"
#include "pal/l01_callback_head.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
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
extern f32 D_00222B60;
extern vu0_q moby_get_random_surface_point(Type1 *, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern void func_0044E7A8(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, s32, s32);
extern void func_0044F390(void *, Type1 *, vu0_q, s32, f32, s32, s32);
extern s32 func_00454480(s32 from, s32 to, f32 blend);
extern void func_L01_00533748(Type1 *);
extern void func_L01_00532B68(Type1 *);
extern void func_L01_00532F18(Type1 *);
extern void func_L01_00532CC0(Type1 *);
extern void func_L01_00533808(void *);
extern void func_L01_00533040(void *);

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
            vu0_q direction = func_004FF8C0(&D_00223AD0, speed, angle, rand_angle());
            if (scripted_scene.state == 22)
                func_0044E7A8(&D_00222C20, &position, &direction, 12, 2, 0, NULL, 0, 0, 0xFF204020);
            if (scripted_scene.state == 23)
                func_0044E7A8(&D_00222C20, &position, &direction, 12, 2, 0, NULL, 0, 0, 0xFFFF8040);
            if (scripted_scene.state == 24)
                func_0044E7A8(&D_00222C20, &position, &direction, 12, 2, 0, NULL, 0, 0, 0xFF20AAFF);
            if (scripted_scene.state == 25)
                func_0044E7A8(&D_00222C20, &position, &direction, 12, 2, 0, NULL, 0, 0, 0xFFFFFFFF);
        }
        if (scripted_scene.age == 67) {
            func_L01_00533748(second);
            D_00222B60 = 0.6f;
        }
        if (D_00222B60 > 0.0f) {
            D_00222B60 -= 0.03f;
            if (D_00222B60 < 0.0f)
                D_00222B60 = 0.0f;
        }
        if (!(game_frame_count & 7))
            func_L01_00532B68(second);
        if (scripted_scene.state == 22) {
            func_0044F390(&D_00222C20, first, 0, 0xFFFF, 2.0f, 0xFF204020, 1);
            func_0044F390(&D_00222C20, second, 0, 0xFFFF, 2.0f, 0xFF204020, 1);
        }
        if (scripted_scene.state == 23) {
            func_0044F390(&D_00222C20, first, 0, 0xFFFF, 2.0f, 0xFFFF8040, 1);
            func_0044F390(&D_00222C20, second, 0, 0xFFFF, 2.0f, 0xFFFF8040, 1);
        }
        if (scripted_scene.state == 24) {
            func_0044F390(&D_00222C20, first, 0, 0xFFFF, 2.0f, 0xFF20AAFF, 1);
            func_0044F390(&D_00222C20, second, 0, 0xFFFF, 2.0f, 0xFF20AAFF, 1);
        }
        if (scripted_scene.state == 25) {
            func_0044F390(&D_00222C20, first, 0, 0xFFFF, 2.0f, 0xFFFFFFFF, 1);
            func_0044F390(&D_00222C20, second, 0, 0xFFFF, 2.0f, 0xFFFFFFFF, 1);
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
        callback_list_append(&draw_callbacks, func_L01_00533808, second);
    func_L01_00532F18(second);
    func_L01_00532CC0(second);
    callback_list_append(&draw_callbacks, func_L01_00533040, second);
}
