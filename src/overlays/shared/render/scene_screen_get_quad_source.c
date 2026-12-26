/* cflags: -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 D_0022FEA4;
extern u8 D_003B3C00[];

/* Points the scene screen's quad source at the fixed record D_003B3C00 and returns it. */
s32 scene_screen_get_quad_source(void) {
    D_0022FEA4 = (s32)D_003B3C00;
    return (u32)D_003B3C00;
}
