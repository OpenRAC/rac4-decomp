/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 _p0[0x1C];
    long *f1C;
    s32 f20;
    u8 _p24[0x48 - 0x24];
    long f48[16];
} Type1;

s32 func_L00_00552BD8(Type1 *vm, s32 op, s32 target, s32 byte_low, s32 byte_high) {
    long *dest;

    if (!(target & 0x80)) {
        return 2;
    }
    dest = vm->f48 + (target & 0xF);
    switch (op) {
    case 0:
        *dest = byte_low | (byte_high << 8);
        break;
    case 1:
        *dest = *(u16 *)dest | ((long)(byte_low | (byte_high << 8)) << 16);
        break;
    case 2:
        *dest = vm->f1C[vm->f20++];
        break;
    default:
        return 2;
    }
    return 0;
}
