#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"

s32 func_005004E0();
s32 scene_screen_get_moby_source();
extern s32 scene_effects_mode_view[];
#define D_0023C170 (D_0023C170_[0])

/* Runs the routine for the current mode in `scene_effects_mode`: 0 or 1. */
void func_L15_00500430(void) {
    switch (scene_effects_mode) {
    case 0:
        scene_screen_get_moby_source();
        return;
    case 1:
        func_005004E0();
        break;
    }
}
