/* cflags: -G0 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 D_0022FEA0;
extern u8 scene_screen_moby_source[];

/* Points the scene screen's moby source at the fixed record `scene_screen_moby_source` and returns it. */
s32 scene_screen_get_moby_source(void) {
    D_0022FEA0 = (s32)scene_screen_moby_source;
    return (u32)scene_screen_moby_source;
}
