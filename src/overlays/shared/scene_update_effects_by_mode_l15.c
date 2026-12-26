/* cflags: -Wuninitialized */
#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"

extern s64 scene_moby_vanish_effects_l15(void);
extern s64 ship_exhaust_update(void);
extern s32 scene_effects_mode[];

/* Runs func_00501AF8 when `scene_effects_mode` is 1 and func_00501770 when it is 2. */
void scene_update_effects_by_mode_l15(void)
{
    if (scene_effects_mode[0] != 1) {
        if (scene_effects_mode[0] == 2)
            ship_exhaust_update();
    } else {
        scene_moby_vanish_effects_l15();
    }
}
