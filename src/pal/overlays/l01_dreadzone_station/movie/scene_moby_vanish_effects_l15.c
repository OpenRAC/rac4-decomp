#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Moby {
    u8 _p0[0x10];
    u128 position;
    u8 _p20[3];
    u8 opacity;
    u8 _p24[0x31 - 0x24];
    u8 visible;
    u8 _p32[2];
    u16 flags;
} Moby;

typedef struct Vars {
    u8 _p0[0x74];
    s32 x74;
    u8 _p78[0x1FC - 0x78];
    Moby *x1FC;
} Vars;

extern Vars scripted_scene;
extern f32 D_002224E0;
s32 scene_vanish_countdown = 0;

extern void spark_spawn_falling(u128, f32);
extern void drifting_speck_spawn(u128, f32);
extern s32 timer_tick_pal(s32 *);

/* Scripted scene step: fades one of the scene's mobys in, then from scene clock 83 hides it for
   about 50 frames behind spawned sparks and specks. */
void scene_moby_vanish_effects_l15(void)
{
    s32 i;

    scripted_scene.x1FC->flags |= 0x2000;
    if (scripted_scene.x74 == 0x53) {
        scene_vanish_countdown = 0x32;
    }
    if (D_002224E0 >= 0.0f) {
        D_002224E0 -= 0.05f;
    }
    if (scene_vanish_countdown == 0) {
        if (scripted_scene.x1FC->opacity != 0x7F) {
            scripted_scene.x1FC->opacity += 4;
        }
    }
    if (scene_vanish_countdown > 0) {
        scripted_scene.x1FC->visible = 0;
        scripted_scene.x1FC->opacity = 0;
        if (scripted_scene.x74 % 10 == 0) {
            for (i = 199; i >= 0; i--) {
                spark_spawn_falling(scripted_scene.x1FC->position, 1.0f);
            }
        }
        for (i = 0; i < ((75 - scene_vanish_countdown) / 8) * 0.5f; i++) {
            drifting_speck_spawn(scripted_scene.x1FC->position, 1.0f);
        }
        if (timer_tick_pal(&scene_vanish_countdown) != 0) {
            D_002224E0 = 0.6f;
            scripted_scene.x1FC->visible = 1;
            scripted_scene.x1FC->opacity = 3;
        }
    }
}
