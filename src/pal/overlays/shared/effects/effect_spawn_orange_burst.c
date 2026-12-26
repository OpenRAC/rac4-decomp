/* cflags: -mno-split-addresses */
#include "pal/effect_00493E80.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern u128 D_00222C50;
extern void vector_random_speed_pal(u128 *, f32, f32);
extern s32 rand_int_pal(s32, s32);
extern void particle_spawn_trail(u128 *, u128 *, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void particle_spawn_shrinking_spark(u128 *, f32, f32, s32, s32, s32, s32, u128 *, s32, s32, s32, s32);

// Ten calls of `particle_spawn_trail` from the given position with a random direction, then four
// `particle_spawn_flat_ring` and three `particle_spawn_shrinking_spark` calls with fixed parameters around it.
void effect_spawn_orange_burst(u128 pos) {
    u128 dir;
    u128 *ref = &D_00222C50;
    s32 i;

    for (i = 9; i >= 0; i--) {
        vector_random_speed_pal(&dir, 0.10000001f, 0.20000002f);
        particle_spawn_trail(&pos, &dir, 0.075f, 0.25f, 0.5f, 0.5f, (rand_int_pal(10, 25) * 5 + 2) / 6, 0x80004EFF,
                          0xFF, 0, 0);
    }
    particle_spawn_flat_ring(&pos, 0xE, 3.5f, 0.1f, 0x80004EFF, 2, 1, *ref, 0.0f, 1);
    particle_spawn_flat_ring(&pos, 0xE, 2.5f, 0.1f, 0x80004EFF, 2, -1, *ref, 0.0f, 1);
    particle_spawn_flat_ring(&pos, 0xE, 1.75f, 0.1f, 0xC0FFFFFF, 2, 1, *ref, 0.0f, 1);
    particle_spawn_flat_ring(&pos, 0xE, 1.25f, 0.1f, 0xB0FFFFFF, 2, -1, *ref, 0.0f, 1);
    particle_spawn_shrinking_spark(&pos, 0.71999997f, 0.56f, 0x11, 0x46787878, 2, 2, ref, 0, 2, 6, 1);
    particle_spawn_shrinking_spark(&pos, 1.36f, 0.56f, 0x11, 0x46787878, 2, -1, ref, 1, 2, 6, 1);
    particle_spawn_shrinking_spark(&pos, 1.6f, 1.2f, 0x11, 0x2D787878, 2, 1, ref, 1, 2, 6, 1);
}
