/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    long count;
    s32 depth;
} C;

typedef struct {
    u8 _p0[0x10];
    u8 *f10;
    u8 _p14[0x48 - 0x14];
    long regs[16];
    s32 fC8;
    s32 fCC;
    s32 fD0;
    s32 fD4;
    C *fD8;
} T;

/* Script opcode: stores the result of a 64-bit operation on two operands into a register. */
s32 func_L00_00552AC8(T *a0, s32 op, s32 a2, s32 a3, s32 a4) {
    long *dst;
    long x, y;

    if (!(a2 & 0x80)) {
        return 2;
    }
    dst = a0->regs + (a2 & 0xF);
    x = (a3 & 0x80) ? *(a0->regs + (a3 & 0xF)) : a3;
    y = (a4 & 0x80) ? *(a0->regs + (a4 & 0xF)) : a4;
    switch (op) {
    case 0:
        *dst = x + y;
        break;
    case 1:
        *dst = x - y;
        break;
    case 2:
        *dst = x * y;
        break;
    case 3:
        if (y == 0) {
            return 5;
        }
        *dst = x / y;
        break;
    case 4:
        if (y == 0) {
            return 5;
        }
        *dst = x % y;
        break;
    case 5:
        *dst = x | y;
        break;
    case 6:
        *dst = x & y;
        break;
    case 7:
        *dst = x ^ y;
        break;
    default:
        return 2;
    }
    return 0;
}
