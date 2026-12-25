#include "common.h"
#include "names/levels.h"

extern void *func_00607800(s32);
extern void func_006179F0(void *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Allocates a particle of type 0x61 and, when that succeeds, sets it up from the arguments;
   returns it, or 0. */
void *particle_type_61_spawn(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f0, f32 f1, f32 f2) {
    void *ptr = func_00607800(0x61);
    if (ptr != 0) {
        func_006179F0(ptr, a0, a1, a2, a3, a4, a5, a6, a7, f0, f1, f2);
    }
    return ptr;
}
