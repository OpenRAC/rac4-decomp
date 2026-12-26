/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_02.h"
#include "names/levels.h"

extern void moby_lightning_ring_draw(s32, s32, f32, f32);
extern s32 quad_corners_short[];
extern s32 D_22259C[];
extern s32 lightning_ring_core_vertices_short[];
extern s32 lightning_ring_glow_vertices_short;

/* Publish `quad_corners_short` in `lightning_ring_core_vertices_short` and D_22259C in `lightning_ring_glow_vertices_short`, then run the shared
   routine twice for this object (type 8 with 2.5/0.0, then type 6 with
   1.2/0.5235988). */
void sparking_lift_draw_rings(s32 object) {
    lightning_ring_core_vertices_short[0] = quad_corners_short[0];
    lightning_ring_glow_vertices_short = D_22259C[0];
    moby_lightning_ring_draw(object, 8, 2.5f, 0.0f);
    moby_lightning_ring_draw(object, 6, 1.2f, 0.52359879f);
}
