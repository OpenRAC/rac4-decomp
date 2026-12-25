#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x28B];
    u8 x28B;
    u8 pad28C[0x5F0 - 0x28C];
    s32 x5F0;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *xAC;
} Moby;

typedef struct {
    u32 x0;
} Info;

extern void *func_L01_00429658(f32, u128 *, u128 *, Moby *, s32, Info *, s32, u32, f32);
extern void func_L01_00428BB0(u8 *, s32);
extern void func_L01_00428BF0(void *, s16);
extern void func_L01_004425F0(s32, u128, u128 *, s32, u32, u32, f32, f32, f32);

/* Spawns an effect from a to b on moby m, then a second effect at a. */
void func_L01_0045BF60__pal(Moby *m, u128 a, u128 b)
{
    Vars *v = m->xAC;
    Info c;
    void *r;

    c.x0 = 0x80000000;
    r = func_L01_00429658(10.0f, &a, &b, m, 1, &c, -1, 0xFFFFFFFF, (f32)v->x28B);
    if (r != 0) {
        func_L01_00428BB0(r, 4);
        func_L01_00428BF0(r, 0x19);
        func_L01_004425F0(v->x5F0, a, 0, -1, 0x84204080, 0x84204080, 0.5f, 1.0f, 1.25f);
    }
}
