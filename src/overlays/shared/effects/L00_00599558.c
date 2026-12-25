/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Data;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Data *data;
    u8 pad28[0x70 - 0x28];
    f32 size;
} Moby;

typedef struct {
    u8 pad0[0x74];
    s32 frame;
    u8 pad78[0x1F0 - 0x78];
    Moby *right;
    Moby *left;
} Scene;

s32 D_0021E2B8 = 0xffffffff;
struct {
    vu0_q *value;
} D_0021E2A0 = { 0 };
extern Scene scripted_scene;
extern f32 math_sin(f32);
extern s32 color_mix(s32, s32, f32);
extern s32 rand_below(s32);
extern void func_00479580(void *, s32);
extern void func_004F25D8(s32);
extern void func_L00_00684778(s32);
extern s32 func_L00_006847D8(s32);

/* Lights the two lamps of a scene by its frame: they flicker, then pulse with a sound, then stay on. */
void func_L00_00599558(void)
{
    Moby *left, *right;
    s32 color;

    if (scripted_scene.frame == D_0021E2B8) {
        return;
    }
    D_0021E2B8 = scripted_scene.frame;
    left = scripted_scene.left;
    right = scripted_scene.right;
    if (scripted_scene.frame >= 0xA2 && scripted_scene.frame < 0xC8) {
        if (scripted_scene.frame == 0xA2) {
            func_004F25D8(2);
        }
        color = rand_below(5) != 0 ? 0x80808080 : 0x20202020;
        func_00479580(left, color);
        func_00479580(right, color);
    } else if (scripted_scene.frame >= 0xC8 && scripted_scene.frame < 0x17C) {
        if (func_L00_006847D8(5) == 0) {
            func_004F25D8(5);
        }
        color = color_mix(0x502020FF, 0x50202020,
                              (math_sin((f32)(scripted_scene.frame % 30) / 30.0f * 2.0f * 3.1415927f - 3.1415927f) + 1.0f) * 0.5f);
        func_00479580(left, color);
        func_00479580(right, color);
    } else if (scripted_scene.frame >= 0x17C) {
        if (func_L00_006847D8(5) != 0) {
            func_L00_00684778(5);
        }
        func_00479580(left, 0x50406040);
        func_00479580(right, 0x50406040);
    }
    left->size = left->data->f24 * 5.0f;
    left->position = vu0_add_xyz(left->position, *D_0021E2A0.value);
}
