#include "common.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef int s128 __attribute__((mode(TI)));

extern s32 lightning_ring_core_colors_short[];
extern s32 lightning_ring_glow_colors_short[];
extern f32 lightning_ring_uvs_short[];
u8 sparking_lift_tables_initialized __attribute__((section(".sdata"))) = 0;

extern void moby_set_interact_record(void *object, s32 a1, s32 a2, s32 a3, s32 a4);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

/* Fills the shared 96-entry color and corner tables on the first call, then sets the moby up:
   keeps its position in its pvars and moves it to state 1. */
void sparking_lift_init(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 i;

    if (sparking_lift_tables_initialized == 0) {
        for (i = 0; i < 0x60; i++) {
            f32 u = (f32)(i & 1);
            f32 v = (f32)((i & 2) >> 1);
            lightning_ring_core_colors_short[i] = -1;
            lightning_ring_glow_colors_short[i] = 0x20FF8000;
            lightning_ring_uvs_short[i * 2 + 1] = u;
            lightning_ring_uvs_short[i * 2] = v;
        }
        sparking_lift_tables_initialized = 1;
    }
    moby_set_interact_record(moby, 4, 1, 1, 0);
    *(s128 *)(vars + 0x110) = *(s128 *)(moby + 0x10);
    moby_set_state_level(moby, 1, -1);
}
