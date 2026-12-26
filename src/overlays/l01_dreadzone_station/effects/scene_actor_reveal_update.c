#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int Type1 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    Type1 f10;
    u8 pad20[3];
    u8 f23;
    u8 pad24[0xD];
    u8 f31;
    u8 pad32[2];
    u16 f34;
} Type2;

typedef struct {
    u8 pad0[0x74];
    s32 frame;
    u8 pad78[0x178];
    Type2 *f1F0;
} ScriptedScene;

extern ScriptedScene scripted_scene_short[];
extern f32 view_flash_intensity_short;
s32 scene_actor_reveal_ticks_short = 0;
extern void func_0052D4F0(Type1, f32);
extern void func_0052D660(Type1, f32);
extern s32 func_L00_005BC980(void *p);

/* Update the object's flags and emit effects while the countdown is active. */
void scene_actor_reveal_update(void)
{
    Type2 *obj = scripted_scene_short[0].f1F0;
    s32 i;

    obj->f34 |= 0x2000;
    if (scripted_scene_short[0].frame == 320) {
        scene_actor_reveal_ticks_short = 60;
    }
    if (view_flash_intensity_short >= 0.0f) {
        view_flash_intensity_short -= 0.05f;
    }
    if (scene_actor_reveal_ticks_short == 0) {
        Type2 *current = scripted_scene_short[0].f1F0;
        if (current->f23 != 127) {
            current->f23 += 4;
        }
    }
    if (scene_actor_reveal_ticks_short > 0) {
        scripted_scene_short[0].f1F0->f31 = 0;
        scripted_scene_short[0].f1F0->f23 = 0;
        if (scripted_scene_short[0].frame % 10 == 0) {
            for (i = 199; i >= 0; i--) {
                func_0052D4F0(scripted_scene_short[0].f1F0->f10, 1.0f);
            }
        }
        for (i = 0; (f32)i < (f32)((90 - scene_actor_reveal_ticks_short) / 8) * 0.5f; i++) {
            func_0052D660(scripted_scene_short[0].f1F0->f10, 1.0f);
        }
        if (func_L00_005BC980(&scene_actor_reveal_ticks_short)) {
            view_flash_intensity_short = 0.6f;
            scripted_scene_short[0].f1F0->f31 = 1;
            scripted_scene_short[0].f1F0->f23 = 3;
        }
    }
}
