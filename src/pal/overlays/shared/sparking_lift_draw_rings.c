/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

extern s32 quad_corners_short;
extern s32 D_L02_0022269C;
extern s32 lightning_ring_core_vertices_short;
extern s32 D_L02_00223834;
extern void moby_lightning_ring_draw(u8 *moby, s32 count, f32 scale, f32 angle);

/* Reset the two level buffer addresses before running both passes. */
void sparking_lift_draw_rings(u8 *moby) {
    lightning_ring_core_vertices_short = quad_corners_short;
    D_L02_00223834 = D_L02_0022269C;
    moby_lightning_ring_draw(moby, 8, 2.5f, 0.0f);
    moby_lightning_ring_draw(moby, 6, 1.2f, 0.5235988f);
}
