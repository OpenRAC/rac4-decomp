#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u128 f0;
    u8 f10[0x380];
    u8 f390[0xA8];
    f32 f438;
    u8 f43C[0x34];
} Type1;

typedef struct {
    u8 f0[0x2EFC];
    Type1 *f2EFC;
    u8 f2F00[0x2F0];
} Type2;

extern u8 func_L00_005B5030(void *arg0);
extern s32 func_L01_0055A6E0(u128 arg0, u128 arg1, f32 arg2, f32 arg3, u128 arg4, void *arg5);
extern s32 D_0021E824;
extern s32 D_0021E828;
extern s32 D_0021DD9C;
extern s32 *D_0021DDA4;
extern Type1 D_230280[];
extern u128 D_2301C0[];
extern s32 D_242140[];
extern Type2 D_368F60[];

/* Dispatch to func_L01_0055A6E0 using the active entry in D_230280 or scanning D_368F60 until a call returns not -1. */
s32 func_L01_0055AAA8(s32 arg0, u128 arg1, u128 arg2, f32 arg3, f32 arg4) {
    s32 i;
    s32 rv;
    Type2 *ptr;
    Type1 *p;

    if (func_L00_005B5030(D_242140)) {
        return func_L01_0055A6E0(arg1, arg2, arg4, D_230280[D_0021DD9C].f438, D_2301C0[0], &D_2301C0[2]);
    }
    if (D_0021E824 == 0 && D_0021E828 == 0) {
        return func_L01_0055A6E0(arg1, arg2, arg4, D_230280[0].f438, D_230280[0].f0, D_230280[0].f390);
    }
    ptr = D_368F60;
    for (i = 0; i < *D_0021DDA4; i++, ptr = &D_368F60[i]) {
        p = ptr->f2EFC;
        rv = func_L01_0055A6E0(arg1, arg2, arg4, p->f438, p->f0, p->f390);
        if (rv != -1) {
            return rv;
        }
    }
    return -1;
}
