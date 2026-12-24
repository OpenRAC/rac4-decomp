/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
    void *fC;
    u32 f10;
} Type1;
extern u8 D_00194E70[];
extern u8 D_00194E80[];
extern u8 D_00194E90[];
extern Type1 D_001AD858;

/* Checks the DMA settings and writes them to the controller, then keeps a copy; a negative number tells which one is out of range. */
s32 func_00139BC0(Type1 *env)
{
    u32 ctrl;
    u32 priority;
    u32 skip;
    u32 ring;
    u32 mask;

    ctrl = *(volatile u32 *)0x1000E000;
    priority = *(volatile u32 *)0x1000E020;
    skip = *(volatile u32 *)0x1000E030;
    ring = *(volatile u32 *)0x1000E050;
    mask = *(volatile u32 *)0x1000E040;
    if (env->f0 >= 10) {
        return -1;
    }
    if (env->f1 >= 10) {
        return -2;
    }
    if (env->f2 >= 10) {
        return -3;
    }
    if (env->f3 >= 7) {
        return -4;
    }
    ctrl = (ctrl & ~0x30) | (D_00194E70[env->f0] << 4);
    ctrl = (ctrl & ~0xC0) | (D_00194E80[env->f1] << 6);
    ctrl = (ctrl & ~0xC) | (D_00194E90[env->f2] << 2);
    if (env->f3 != 0) {
        ctrl |= 2;
        ctrl = (ctrl & ~0x300) | ((env->f3 - 1) << 8);
    } else {
        ctrl &= ~2;
    }
    priority = (env->f4 << 16) | env->f6;
    skip = (env->fA << 16) | env->f8;
    ring = (u32)env->fC;
    mask = env->f10;
    *(volatile u32 *)0x1000E000 = ctrl;
    *(volatile u32 *)0x1000E020 = priority;
    *(volatile u32 *)0x1000E030 = skip;
    *(volatile u32 *)0x1000E050 = ring;
    *(volatile u32 *)0x1000E040 = mask;
    D_001AD858 = *env;
    return 0;
}
