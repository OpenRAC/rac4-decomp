/* cflags: -G16 -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"

extern f32 D_002224E0[4];

typedef struct Moby {
    u8 _p0[0x10];
    vu0_q position;
    u8 _p20[3];
    u8 opacity;
    u8 _p24[0x31 - 0x24];
    u8 visible;
} Moby;

typedef struct ScriptedScene {
    u8 _p0[0x74];
    s32 clock;
    u8 _p78[0x1FC - 0x78];
    Moby *x1FC;
    Moby *x200;
    Moby *x204;
} ScriptedScene;

extern ScriptedScene scripted_scene;
s32 scene_vanish_frames_left = 0xffffffff;

extern void scene_break_object_l02(Moby *, vu0_q);
extern void spark_spawn_falling(vu0_q, f32);
extern void drifting_speck_spawn(vu0_q, f32);
extern s32 timer_tick(s32 *);

/* Scripted scene step: fires one shot at clock 0x8BE, then from clock 0x9B0 hides two of the
   scene's mobys for about 60 frames behind spawned sparks and specks. */
void scene_mobys_vanish_effects_l02(void)
{
    s32 i;

    if (scripted_scene.clock == 0x8BE) {
        scene_break_object_l02(scripted_scene.x204, vu0_add_xyz(scripted_scene.x204->position, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x40000000, 0))));
    }
    if (scripted_scene.clock == 0x9B0) {
        scene_vanish_frames_left = 0x3C;
    }
    if (D_002224E0[0] >= 0.0f) {
        D_002224E0[0] -= 0.05f;
    }
    if (scene_vanish_frames_left == 0) {
        if (scripted_scene.x200->opacity != 0x7F) {
            scripted_scene.x200->opacity += 4;
        }
        scripted_scene.x1FC->opacity = scripted_scene.x200->opacity;
    }
    if (scene_vanish_frames_left > 0) {
        scripted_scene.x200->visible = 0;
        scripted_scene.x200->opacity = 0;
        scripted_scene.x1FC->visible = 0;
        scripted_scene.x1FC->opacity = 0;
        if (scripted_scene.clock % 10 == 0) {
            for (i = 199; i >= 0; i--) {
                spark_spawn_falling(scripted_scene.x200->position, 1.0f);
            }
        }
        for (i = 0; i < ((90 - scene_vanish_frames_left) / 8) * 0.5f; i++) {
            drifting_speck_spawn(scripted_scene.x200->position, 1.0f);
        }
        if (timer_tick(&scene_vanish_frames_left) != 0) {
            D_002224E0[0] = 0.6f;
            scripted_scene.x200->visible = 1;
            scripted_scene.x200->opacity = 3;
            scripted_scene.x1FC->visible = 1;
            scripted_scene.x1FC->opacity = 3;
        }
    }
}
