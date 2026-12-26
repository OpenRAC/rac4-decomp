#include "common.h"
#include "names/levels.h"

s32 scene_mobys_vanish_effects_l02();
s32 scene_timed_effects_l02();
extern s32 D_0023C1F0_[];
#define D_0023C1F0 (D_0023C1F0_[0])

/* Dispatches on the value at D_0023C1F0, probably the scripted scene's mode: one routine for 0,
   another for 4, nothing otherwise. */
void scripted_scene_mode_effects_l02(void) {
    if (D_0023C1F0 != 0) {
        if (D_0023C1F0 == 4) {
            scene_timed_effects_l02();
        }
    } else {
        scene_mobys_vanish_effects_l02();
    }
}
