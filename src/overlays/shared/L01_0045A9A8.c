#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x288];
    u8 x288;
    u8 x289;
    u8 x28A;
    u8 pad28B[0x5F0 - 0x28B];
    s32 x5F0;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *xAC;
    u8 padB0[0xBC - 0xB0];
    s16 xBC;
} Moby;

typedef struct {
    u32 x0;
    u8 pad4[0xC];
} Info;

extern void func_004E1F90(s32, s32, void *);
extern u128 func_L01_0045B2F8(Moby *);
extern void func_L01_0045AD58(Moby *, s32, u128, u128 *, u128 *, s32, f32, f32);
extern void *func_L01_004289F0(f32, u128 *, u128 *, Moby *, s32, Info *, s32, u32, f32);
extern void func_L01_00428BB0(void *, s32);
extern void func_L01_00428BF0(void *, s32);
extern void func_L01_00441588(s32, u128, u128 *, s32, u32, u32, f32, f32, f32);

/* Plays the sounds for the moby's class and sends its hit effect. */
void func_L01_0045A9A8(Moby *m) {
    Vars *v = m->xAC;
    u128 a[1];
    u128 b[1];
    Info c;
    void *r;

    if (m->xBC == 0x26D1 || m->xBC == 0x26D7) {
        func_004E1F90(0xF, 0, m);
    }
    if (m->xBC == 0x26CF || m->xBC == 0x26D3) {
        func_004E1F90(0xE, 0, m);
    } else {
        func_004E1F90(6, 0, m);
    }
    func_L01_0045AD58(m, 2, func_L01_0045B2F8(m), a, b, 0, 0.17453292f, 0.52359879f);
    c.x0 = 0x80000000;
    r = func_L01_004289F0(16.0f, a, b, m, 1, &c, -1, 0xFFFFFFFF, (f32)v->x28A);
    if (r != 0) {
        func_L01_00428BB0(r, 4);
        func_L01_00428BF0(r, 0x64);
        func_L01_00441588(v->x5F0, a[0], b, -1, 0x84304080, 0x84304080, 0.5f, 1.0f, 1.25f);
    }
}
