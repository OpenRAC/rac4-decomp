#include "common.h"

typedef int u128 __attribute__((mode(TI)));
extern f32 func_L00_005DD730(void *arg0);
extern f32 func_L00_005E6118(f32, f32);
extern void func_L00_005F69F0(void *, u128, f32);
extern void func_L00_005F6AE0(void *, f32, s32, void *, s32, s32, s32);
extern void func_L00_005F6C28(void *, int, int);
extern int func_L01_00592EB8(float x, float y, float z, void *object, int bone, int mode, int first, int second, int third);
extern s32 func_L01_004C22F0(void *object, s32 event);

// Per-state update for an object: state 0 stores a timer, 1 runs the timed checks, 4 registers a handler; returns 1.
s32 func_L01_004C2178(void *a0, s32 a1) {
    u8 *s1;

    s1 = *(u8 **)((u8 *)a0 + 0xAC);
    switch (a1) {
    case 0:
        *(f32 *)(s1 + 0x498) = func_L00_005E6118(1.70000005f, 1.70000005f);
        break;
    case 1:
        func_L00_005F69F0(a0, *(u128 *)(s1 + 0x500), *(f32 *)(s1 + 0x498) * 0.0166666675f);
        if (func_L00_005DD730(a0) >= 11.0f && func_L00_005DD730(a0) <= 13.0f) {
            func_L01_00592EB8(1.0f, (f32)s1[0x352], 2.0f, a0, 2, 0x801, 0, 1, 0);
        }
        if (func_L00_005DD730(a0) >= 19.0f) {
            func_L00_005F6C28(a0, s1[0x123], 0);
        }
        break;
    case 4:
        func_L00_005F6AE0(a0, 0.0f, 0xC, (void *)func_L01_004C22F0, 0, 0, 0);
        break;
    }
    return 1;
}
