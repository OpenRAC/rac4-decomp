/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern u8 *D_00222DA0;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
} Vars;

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x90];
    Vars *fAC;
} Moby;

static __inline__ vu0_q max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* Gives the place of the object's linked entry, no lower than the object itself. */
void func_L01_004B13B0(Moby *moby, vu0_q *out) {
    s32 index = moby->fAC->f18;

    if (index != -1) {
        *out = *(vu0_q *)(D_00222DA0 + index * 0x80 + 0x30);
    }
    *out = max_z(*out, vu0_float_x(moby->f18));
}
