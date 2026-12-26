/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"
/* Spawns ten random burst particles at a position, then the ring and glow effects around it. */

typedef unsigned int u128 __attribute__((mode(TI)));

extern u128 D_00222B50;
extern void vector_random_speed(u128 *, f32, f32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_trail(u128 *, u128 *, s32, f32, f32, f32, f32, u32, s32, s32, s32);
extern void particle_spawn_flat_ring(u128 *, s32, u32, s32, s32, u128, s32, f32, f32, f32);
extern void particle_spawn_shrinking_spark(u128 *, s32, u32, s32, s32, f32, f32, u128 *, s32, s32, s32, s32);

/* Spawns ten random orange trail particles at a position, then rings and glows around it. */
void effect_spawn_orange_burst(u128 pos) {
    u128 velocity;
    s32 i;
    u128 *ring = &D_00222B50;

    for (i = 0; i < 10; i++) {
        vector_random_speed(&velocity, 0.083333336f, 0.16666667f);
        particle_spawn_trail(&pos, &velocity, rand_int(10, 25), 0.075f, 0.25f, 0.5f, 0.5f, 0x80004EFF, 0xFF, 0, 0);
    }
    particle_spawn_flat_ring(&pos, 0xE, 0x80004EFF, 2, 1, *ring, 1, 3.5f, 0.1f, 0.0f);
    particle_spawn_flat_ring(&pos, 0xE, 0x80004EFF, 2, -1, *ring, 1, 2.5f, 0.1f, 0.0f);
    particle_spawn_flat_ring(&pos, 0xE, 0xC0FFFFFF, 2, 1, *ring, 1, 1.75f, 0.1f, 0.0f);
    particle_spawn_flat_ring(&pos, 0xE, 0xB0FFFFFF, 2, -1, *ring, 1, 1.25f, 0.1f, 0.0f);
    particle_spawn_shrinking_spark(&pos, 0x14, 0x46787878, 2, 2, 0.71999997f, 0.56f, ring, 0, 2, 6, 1);
    particle_spawn_shrinking_spark(&pos, 0x14, 0x46787878, 2, -1, 1.36f, 0.56f, ring, 1, 2, 6, 1);
    particle_spawn_shrinking_spark(&pos, 0x14, 0x2D787878, 2, 1, 1.6f, 1.2f, ring, 1, 2, 6, 1);
}
