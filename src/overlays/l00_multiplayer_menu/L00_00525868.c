/* cflags: @ee29 -O3 -G0 */
#include "common.h"

extern void func_0011A370(u8 *, u8 *, s32, s32);
extern u8 D_00476F80[];
extern u8 D_004AE380[];

void func_L00_00525868(s16 *arg0, s32 arg1, u8 *arg2, s32 arg3) {
    u8 buf[0x80];
    s32 bits = arg3;
    s32 idx;
    s32 i;
    s32 j;
    s32 sh;
    u32 mask;
    u32 clear;

    if (arg1 < 0) {
        arg1 = 1;
        arg2 = D_00476F80;
    } else {
        arg1 = (arg1 < 0x81) ? arg1 : 0x80;
    }
    if (bits == 0) {
        bits = 0x400;
    }
    idx = (bits + 7) / 8;
    sh = (idx << 3) - 8;
    mask = 0xFF << (bits - sh);
    clear = ~mask;
    func_0011A370(buf, arg2, arg1, mask);
    for (i = arg1; i < 0x80; i++) {
        buf[i] = D_004AE380[(buf[i - 1] + buf[i - arg1]) & 0xFF];
    }
    j = 0x80 - idx;
    buf[j] = D_004AE380[buf[j] & clear];
    for (i = 0x7F - idx; i >= 0; i--) {
        buf[i] = D_004AE380[buf[i + 1] ^ buf[i + idx]];
    }
    for (i = 0; i < 0x80; i += 2) {
        s16 *op = arg0 + i / 2;
        *op = buf[i] | (buf[i + 1] << 8);
    }
}
