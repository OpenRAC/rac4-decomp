#include "common.h"

#include "vu0.h"
extern void func_L00_005DE048(void *, s32, void *);
extern void func_L00_0061BE30(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

typedef struct B {
    u32 pad0[0xAC / 4];
    void *fAC;
    u32 pad1[0x3A0 / 4];
    void *f450;
    u32 pad2[6];
    s16 f46C;
} B;

typedef struct A {
    u32 pad[0xAC / 4];
    B *fAC;
} A;

// Build and spawn something with a scaled scalar.
void func_L05_004F3230(A *arg0) {
    u8 buf[32];
    B *b;
    f32 t;
    f32 u;

    b = arg0->fAC;
    t = 1.0f;
    t = t - ((f32)b->f46C / 120.0f);
    func_L00_005DE048(b->f450, 0, buf);
    u = t * 210000.0f;
    qzero(buf + 16);
    func_L00_0061BE30(buf, buf + 16, 2, 0, 0x80204080, 0x80204080, u, u, 0.0f, 0);
}
