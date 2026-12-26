#include "common.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u128 position;
    u8 pad20[3];
    u8 opacity;
    u8 pad24[0x31 - 0x24];
    u8 visible;
    u8 pad32[2];
    u16 flags;
} Moby;

typedef struct {
    u8 pad0[0x74];
    s32 clock;
    u8 pad78[0x1FC - 0x78];
    Moby *vanishing_actor;
} ScriptedScene;

extern ScriptedScene scripted_scene;
extern f32 D_002223E0;
s32 scene_vanish_countdown = 0;

extern void spark_spawn_falling(u128, f32);
extern void drifting_speck_spawn(u128, f32);
extern s32 timer_tick(s32 *);

/* Scripted scene step: fades one of the scene's mobys in, then from scene clock 100 hides it for
   about 60 frames behind spawned sparks and specks. */
void scene_moby_vanish_effects_l15(void) {
    s32 i;

    scripted_scene.vanishing_actor->flags |= 0x2000;
    if (scripted_scene.clock == 0x64) {
        scene_vanish_countdown = 0x3C;
    }
    if (D_002223E0 >= 0.0f) {
        D_002223E0 = D_002223E0 - 0.05f;
    }
    if (scene_vanish_countdown == 0) {
        if (scripted_scene.vanishing_actor->opacity != 0x7F) {
            scripted_scene.vanishing_actor->opacity += 4;
        }
    }
    if (scene_vanish_countdown > 0) {
        scripted_scene.vanishing_actor->visible = 0;
        scripted_scene.vanishing_actor->opacity = 0;
        if (scripted_scene.clock % 10 == 0) {
            for (i = 0; i < 200; i++) {
                spark_spawn_falling(scripted_scene.vanishing_actor->position, 1.0f);
            }
        }
        for (i = 0; (f32)i < (f32)((0x5A - scene_vanish_countdown) / 8) * 0.5f; i++) {
            drifting_speck_spawn(scripted_scene.vanishing_actor->position, 1.0f);
        }
        if (timer_tick(&scene_vanish_countdown)) {
            D_002223E0 = 0.6f;
            scripted_scene.vanishing_actor->visible = 1;
            scripted_scene.vanishing_actor->opacity = 3;
        }
    }
}
