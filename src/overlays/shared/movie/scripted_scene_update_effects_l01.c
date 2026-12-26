#include "common.h"
#include "names/levels.h"

extern s32 D_23F670[];
extern void func_0052F6D0(void);
extern void scene_spark_jets_by_kind_queue(void);
extern void func_L01_0052E7E0(void);
extern void func_L01_0052EA28(void);
extern void scripted_scene_update_frame_effects(void);
extern void scene_anchor_spark_burst_timed(void);
extern void scene_flash_fade_and_actor_reveal(void);
extern void scene_ship_effects_update(void);
extern void scene_queue_camera_glow_late(void);
extern void scene_hero_animation_effects_update(void);
extern void scene_object_reposition_on_cue(void);
extern void scene_mobys_update_by_frame(void);
extern void func_L01_00530208(void);
extern void func_L01_00531478(void);
extern void scene_moby_exhaust_spawn(void);

/* Dispatch on the state in D_23F670 to its handler. */
void scripted_scene_update_effects_l01(void) {
    switch (D_23F670[0]) {
    case 4:
        scene_spark_jets_by_kind_queue();
        break;
    case 8:
        func_L01_0052E7E0();
        break;
    case 13:
        func_L01_0052EA28();
        break;
    case 1000:
        scene_anchor_spark_burst_timed();
        break;
    case 5000:
        scripted_scene_update_frame_effects();
        break;
    case 3:
        scene_flash_fade_and_actor_reveal();
        break;
    case 14:
        func_0052F6D0();
        break;
    case 10:
        scene_ship_effects_update();
        break;
    case 120:
        scene_queue_camera_glow_late();
        break;
    case 2:
        scene_hero_animation_effects_update();
        break;
    case 17:
        scene_object_reposition_on_cue();
        break;
    case 11:
        scene_mobys_update_by_frame();
        break;
    case 22:
    case 23:
    case 24:
    case 25:
        func_L01_00530208();
        func_L01_00531478();
        break;
    case 20:
    case 21:
    case 26:
    case 27:
        scene_moby_exhaust_spawn();
        break;
    }
}
