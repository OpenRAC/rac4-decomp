/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

f32 D_00221A10 = 0.0f;
f32 D_00221A18 = 0.0f;
extern f32 surface_mark_ring_rate_range[];
extern f32 D_00221A1C[];

extern f32 rand_range_pal(f32, f32);

void surface_mark_advance_rings(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 i;
    for (i = 0; i < 4; i++) {
        f32 *a = (f32 *)(vars + 0x40);
        f32 *b = (f32 *)(vars + 0x50);
        f32 *c = (f32 *)(vars + 0x60);
        b[i] += c[i];
        if (b[i] >= 1.0f) {
            b[i] = 0.0f;
            c[i] = rand_range_pal(D_00221A10, surface_mark_ring_rate_range[0]) * 0.0200000014f;
            a[i] = rand_range_pal(D_00221A18, D_00221A1C[0]);
        }
    }
}
