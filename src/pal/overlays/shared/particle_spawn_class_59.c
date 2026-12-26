/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/pal/levels.h"

extern void *evp_pkey_free_forward(s32);
extern void particle_init_moby_glow(void *, s32, s32, s32, f32, s32, s32, f32, s32, s32, s32, f32, u8, s32);

void *particle_spawn_class_59(s32 a0, s32 a1, s32 a2, f32 f0, s32 a3, s32 a4, f32 f1, s32 a5, s32 a6, s32 a7, f32 f2, u8 a8, s32 a9) STACK_ARGS;

/* Allocate an effect of class 0x59 and initialize it from the parameters; returns it or null. */
void *particle_spawn_class_59(s32 a0, s32 a1, s32 a2, f32 f0, s32 a3, s32 a4, f32 f1, s32 a5, s32 a6, s32 a7, f32 f2, u8 a8, s32 a9) {
    void *ptr = evp_pkey_free_forward(0x59);
    if (ptr != 0) {
        particle_init_moby_glow(ptr, a0, a1, a2, f0, a3, a4, f1, a5, a6, a7, f2, a8, a9);
    }
    return ptr;
}
