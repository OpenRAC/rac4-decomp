/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/levels.h"

extern void *func_00490968(s32);
extern void func_L00_00616470(void *, void *, s32, s32, f32, s32, s32, f32, s32, f32, s32, s32, u8, s32);

void *particle_type_59_spawn(void *pos, s32 a1, s32 color, f32 f12, s32 a3, s32 t0, f32 f13, s32 t1, s32 t2, s32 t3, u8 s0, s32 s1, f32 f14) STACK_ARGS;

/* Allocates an effect object of kind 0x59 and sets it up with func_L00_00616470; returns it, or 0 when there is none left. */
void *particle_type_59_spawn(void *pos, s32 a1, s32 color, f32 f12, s32 a3, s32 t0, f32 f13, s32 t1, s32 t2, s32 t3,
                        u8 s0, s32 s1, f32 f14)
{
    void *ptr = func_00490968(0x59);
    if (ptr != 0) {
        func_L00_00616470(ptr, pos, a1, color, f12, a3, t0, f13, t1, f14, t2, t3, s0, s1);
    }
    return ptr;
}
