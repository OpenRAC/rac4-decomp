/* cflags: -G0 */
#include "common.h"
#include "pal/level01_scene_data.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern u8 scene_screen_moby_source[];

/* Points the scene screen's moby source at the fixed record `scene_screen_moby_source` and returns it. */
s32 scene_screen_get_moby_source(void) {
    D_0022FFA0.f0 = scene_screen_moby_source;
    return (u32)scene_screen_moby_source;
}
