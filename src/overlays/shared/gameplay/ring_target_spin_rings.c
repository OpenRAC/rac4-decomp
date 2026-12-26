#include "common.h"
#include "names/level_06.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 ring_target_ring_settings[];
extern f32 func_L00_005BCFE8(f32 a, f32 b);
extern void func_L00_005E4118(void *);

/* Rotates each listed ring by the per-ring speeds (degrees per second) from the table, moves it
   to the target's position and refreshes it. */
void ring_target_spin_rings(u8 *moby) {
    u8 *vars;
    u8 *ring;
    u8 *s2;
    u8 *base;
    u8 **rings;
    s32 i;
    f32 t;

    vars = *(u8 **)(moby + 0xAC);
    i = 0;
    if (*(s16 *)(vars + 0xF8) >= 0) {
        base = ring_target_ring_settings;
        s2 = base + 8;
        rings = (u8 **)(vars + 0xE0);
        do {
            i += 1;
            ring = *rings;
            rings += 1;
            *(f32 *)(ring + 0xF8) = func_L00_005BCFE8(*(f32 *)(ring + 0xF8), *(f32 *)(s2 - 4) * 0.0174532924f * 0.0166666675f);
            t = *(f32 *)s2;
            s2 += 0xC;
            *(f32 *)(ring + 0xF4) = func_L00_005BCFE8(*(f32 *)(ring + 0xF4), t * 0.0174532924f * 0.0166666675f);
            *(u128 *)(ring + 0x10) = *(u128 *)(moby + 0x10);
            func_L00_005E4118(ring);
        } while (*(s16 *)(vars + 0xF8) >= i);
    }
}
