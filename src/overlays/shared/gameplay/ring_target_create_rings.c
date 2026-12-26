#include "common.h"
#include "names/levels.h"

extern s32 ring_target_spawn_ring(void *a, s32 b);
extern void ring_target_spin_rings(void *a);
extern void ring_target_update_scale(int a1);

/* Creates the ring mobys (classes 0x2149 to 0x214D, chosen by mode and count), lists them in the
   vars, then spins and scales them. */
void ring_target_create_rings(void *moby, s32 mode, s32 count) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    s32 *rings;
    s32 ring;

    *(s16 *)(vars + 0xF8) = -1;
    if (mode == 1) {
        ring = ring_target_spawn_ring(moby, 0x2149);
        *(s16 *)(vars + 0xF8) = *(s16 *)(vars + 0xF8) + 1;
        *(s32 *)(vars + (*(s16 *)(vars + 0xF8) << 2) + 0xE0) = ring;
    } else if (mode == 2) {
        ring = ring_target_spawn_ring(moby, 0x214A);
        *(s16 *)(vars + 0xF8) = *(s16 *)(vars + 0xF8) + 1;
        *(s32 *)(vars + (*(s16 *)(vars + 0xF8) << 2) + 0xE0) = ring;
    } else {
        ring = ring_target_spawn_ring(moby, 0x214D);
        rings = (s32 *)(vars + 0xE0);
        *(s16 *)(vars + 0xF8) = *(s16 *)(vars + 0xF8) + 1;
        *(s32 *)((u8 *)rings + (*(s16 *)(vars + 0xF8) << 2)) = ring;
        if (count > 0) {
            ring = ring_target_spawn_ring(moby, 0x214C);
            *(s16 *)(vars + 0xF8) = *(s16 *)(vars + 0xF8) + 1;
            *(s32 *)((u8 *)rings + (*(s16 *)(vars + 0xF8) << 2)) = ring;
        }
        if (count >= 2) {
            ring = ring_target_spawn_ring(moby, 0x214B);
            *(s16 *)(vars + 0xF8) = *(s16 *)(vars + 0xF8) + 1;
            *(s32 *)((u8 *)rings + (*(s16 *)(vars + 0xF8) << 2)) = ring;
        }
    }
    ring_target_spin_rings(moby);
    ring_target_update_scale(moby);
}
