/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x40];
    vu0_q *(*f40)(void *);
} Actions;

typedef struct {
    u8 pad0[0x1F];
    u8 f1F;
    u8 pad20[0x14];
    f32 f34;
    u8 pad38;
    s8 f39;
    u8 pad3A[0x12];
    Actions *f4C;
    s32 f50[2];
    u8 pad58[0x26C];
    s8 f2C4[4];
} Mover;

typedef struct {
    u8 pad0[0xB8];
    void *fB8;
} Owner;

extern void func_00473A88(void *, s32, s32);

static __inline__ vu0_q max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* Throws the mover up to the given height: frees its two slots and sets the upward speed. */
void func_L01_004F4BB8(Owner *owner, Mover *mover, f32 height) {
    s32 i;
    vu0_q *velocity = mover->f4C->f40(owner->fB8);

    for (i = 0; i < 2; i++) {
        s32 slot = mover->f50[i];
        if (slot >= 0) {
            mover->f2C4[slot] = -1;
            mover->f50[i] = -1;
        }
    }
    mover->f39 = -1;
    mover->f34 = sqrt_asm((height + height) / 0.00555555569f) * 0.00555555569f;
    *velocity = max_z(*velocity, vu0_float_x(mover->f34 / 3.0f));
    mover->f1F = 0;
    func_00473A88(owner, 3, -1);
}
