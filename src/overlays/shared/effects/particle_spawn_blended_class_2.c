/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/game.h"
#include "names/levels.h"

extern void *func_L00_00508570(s32);
extern void particle_init_blended(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void *particle_spawn_blended_class_2(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) STACK_ARGS;

/* Allocate an effect of class 2 and initialize it from the parameters; returns it or null. */
void *particle_spawn_blended_class_2(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    void *effect = func_L00_00508570(2);
    if (effect != 0) {
        particle_init_blended(effect, a0, a1, a2, a3, a4, a5, a6, a7, a8);
    }
    return effect;
}
