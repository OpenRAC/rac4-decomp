#include "common.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

u8 *D_gp_obj = 0;
extern s32 draw_camera;
extern s32 effect_sphere_is_visible(s32 *, u8 *, f32, f32);

/* Returns 1 when the tracked moby exists, its pvar word at +0x80 is not negative and a query at
   its position with radius 40 does not return -1. */
s32 hill_is_visible(void) {
    u8 *moby = D_gp_obj;

    if (moby != 0) {
        u8 *pvars = *(u8 **)(moby + 0xAC);
        if (*(s32 *)(pvars + 0x80) >= 0) {
            return effect_sphere_is_visible(&draw_camera, moby + 0x10, 40.0f, *(f32 *)(pvars + 0x78)) != -1;
        }
    }
    return 0;
}
