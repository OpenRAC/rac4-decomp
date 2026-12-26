#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void *evp_pkey_free_forward(s32);
extern void particle_init_falling_puff(void *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

// Allocate an object with `evp_pkey_free_forward` (id 0x61) and, when that succeeds,
// initialize it with `particle_init_falling_puff` from the eight integer and three float
// parameters. Returns the object or null.
void *particle_spawn_class_61(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f0, f32 f1, f32 f2) {
    void *ptr = evp_pkey_free_forward(0x61);
    if (ptr != 0) {
        particle_init_falling_puff(ptr, a0, a1, a2, a3, a4, a5, a6, a7, f0, f1, f2);
    }
    return ptr;
}
