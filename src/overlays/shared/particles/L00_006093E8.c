/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"

extern void *func_00490968(s32);
extern void func_00491920(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void *func_L00_006093E8(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) STACK_ARGS;

/* Allocates an object of kind 2 and sets it up with the nine arguments. Returns the object, or null when there is no room. */
void *func_L00_006093E8(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8)
{
    void *particle = func_00490968(2);

    if (particle != 0) {
        func_00491920(particle, a0, a1, a2, a3, a4, a5, a6, a7, a8);
    }
    return particle;
}
