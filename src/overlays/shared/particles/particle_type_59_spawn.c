/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/game.h"
#include "names/levels.h"

extern void *particle_alloc(s32);
extern void particle_init_moby_glow(void *, void *, s32, s32, f32, s32, s32, f32, s32, f32, s32, s32, u8, s32);

void *particle_type_59_spawn(void *pos, s32 a1, s32 color, f32 f12, s32 a3, s32 t0, f32 f13, s32 t1, s32 t2, s32 t3, u8 s0, s32 s1, f32 f14) STACK_ARGS;

/* Allocates an effect object of kind 0x59 and sets it up with `particle_init_moby_glow`; returns it, or 0 when there is none left. */
void *particle_type_59_spawn(void *pos, s32 a1, s32 color, f32 f12, s32 a3, s32 t0, f32 f13, s32 t1, s32 t2, s32 t3,
                        u8 s0, s32 s1, f32 f14)
{
    void *ptr = particle_alloc(0x59);
    if (ptr != 0) {
        particle_init_moby_glow(ptr, pos, a1, color, f12, a3, t0, f13, t1, f14, t2, t3, s0, s1);
    }
    return ptr;
}
