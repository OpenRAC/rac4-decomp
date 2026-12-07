#include "common.h"

typedef struct {
    char pad0[0x20];
    u8 f20;
    char pad21[0x8B];
    s32 *fAC;
} Type1;

s32 D_002217F0 = 0;
s32 D_002217F4 = 0;
s32 D_002217F8 = 0;
s32 D_00221800[2] = { 0 };
s32 D_00221808[2] = { 0 };
s32 D_00221810[2] = { 0 };

extern void func_L01_0058CDE8(Type1 *);
extern void func_L01_00516098(Type1 *);

/* First call: fills the nine words at fAC from small globals, then runs the common update. */
void func_L01_00458388(Type1 *a0) {
    s32 *p = a0->fAC;

    if (a0->f20 == 0) {
        a0->f20 = 1;
        p[5] = (s32)D_00221800;
        p[4] = (s32)D_00221808;
        p[3] = 2;
        p[1] = D_002217F0;
        p[6] = D_002217F4;
        p[7] = D_002217F8;
        p[2] = (s32)D_00221810;
        p[0] = 0;
        p[8] = D_002217F4;
        func_L01_0058CDE8(a0);
    }
    func_L01_00516098(a0);
}
