/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/game.h"
#include "names/levels.h"

extern void *particle_alloc(s32);
extern void particle_init_blended(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void *particle_spawn_type2(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) STACK_ARGS;

/* Allocates an object of kind 2 and sets it up with the nine arguments. Returns the object, or null when there is no room. */
void *particle_spawn_type2(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8)
{
    void *particle = particle_alloc(2);

    if (particle != 0) {
        particle_init_blended(particle, a0, a1, a2, a3, a4, a5, a6, a7, a8);
    }
    return particle;
}
