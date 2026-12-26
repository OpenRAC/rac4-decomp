/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[3];
    u8 opacity;
    u8 pad24[0x31 - 0x24];
    u8 visible;
    u8 pad32[2];
    u16 mode_flags;
} Moby;

typedef struct ScriptedScene {
    u8 pad0[0x74];
    s32 clock;
    u8 pad78[0x1FC - 0x78];
    Moby *x1FC;
    Moby *x200;
    Moby *x204;
} ScriptedScene;

extern ScriptedScene scripted_scene;
extern f32 D_002225E0;
s32 scene_vanish_frames_left = 0;

extern void scene_break_object_l02(Moby *, vu0_q);
extern void spark_spawn_falling(vu0_q, f32);
extern void drifting_speck_spawn(vu0_q, f32);
extern s32 timer_tick_pal(s32 *);

/* Runs `scene_break_object_l02` above the third object at 0x749, starts a 50-step countdown at 0x813, hides two objects
 * while it runs with effects at the second, and shows them again at its end. */
void scene_mobys_vanish_effects_l02(void)
{
    s32 i;

    if (scripted_scene.clock == 0x749) {
        scene_break_object_l02(scripted_scene.x204, vu0_add_xyz(scripted_scene.x204->position,
                                                       vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x40000000, 0))));
    }
    if (scripted_scene.clock == 0x813) {
        scene_vanish_frames_left = 0x32;
    }
    if (D_002225E0 >= 0.0f) {
        D_002225E0 -= 0.05f;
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
        for (i = 0; i < ((75 - scene_vanish_frames_left) / 8) * 0.5f; i++) {
            drifting_speck_spawn(scripted_scene.x200->position, 1.0f);
        }
        if (timer_tick_pal(&scene_vanish_frames_left) != 0) {
            D_002225E0 = 0.6f;
            scripted_scene.x200->visible = 1;
            scripted_scene.x200->opacity = 3;
            scripted_scene.x1FC->visible = 1;
            scripted_scene.x1FC->opacity = 3;
        }
    }
}
