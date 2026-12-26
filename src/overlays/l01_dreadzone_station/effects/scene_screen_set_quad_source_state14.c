/* cflags: -G0 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 D_0022FEA4;
extern u8 scene_screen_state14_quad_source[];

/* Stores the address of the table `scene_screen_state14_quad_source` in D_0022FEA4 and returns it. */
s32 scene_screen_set_quad_source_state14(void) {
    D_0022FEA4 = (s32)scene_screen_state14_quad_source;
    return (u32)scene_screen_state14_quad_source;
}
