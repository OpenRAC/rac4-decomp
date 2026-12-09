#include "common.h"

extern void func_L00_005AC7C0(void);
extern void func_L00_005B0038(void *, void *, s32);
extern f32 func_L00_005BCE00(f32);
extern f32 func_L00_005BCE18(f32);
extern s32 D_222A9C[];
extern s32 D_23F674[];
extern f32 D_23FEF0[];
extern void func_L01_0052BC30(void);

/* If D_23F674 has reached 0xCA9, register the L01_0052BC30 callback over D_222A9C and store the ratio of two evaluations of 0.225 there. */
void func_L01_0052FBE8(void) {
    f32 a;
    void (*cb)(void);

    if (D_23F674[0] >= 0xCA9) {
        cb = func_L01_0052BC30;
        func_L00_005B0038(D_222A9C, cb, 0);
        a = func_L00_005BCE18(0.225f);
        D_23FEF0[0] = a / func_L00_005BCE00(0.225f);
        func_L00_005AC7C0();
    }
}
