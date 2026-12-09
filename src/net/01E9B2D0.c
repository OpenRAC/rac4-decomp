/* cflags: @ee296 -O2 -G0 -fno-gcse */
#include "net_transfer.h"

struct NetTransferRing {
    s32 f0;
    s32 f4;
    u8 pad8[0x18];
    u8 *f20;
    s32 f24;
    u8 *f28;
    u8 *f2C;
    s32 *f30;
};

extern void func_0011A518(void *, s32, s32);

/* Reserves a block of 64-byte units for size bytes plus an 8-byte header in the ring arg0, wrapping to its start when needed. */
s32 func_01E9B2D0(NetTransferRing *arg0, s32 arg1, u8 **arg2, s32 *arg3, u8 **arg4, s32 *arg5) {
    s32 *hdr;
    u32 count;
    u32 need;
    u8 *base;
    u8 *rd;
    u8 *wr;
    u32 front;
    u32 back;
    u32 len;
    u32 rest;

    count = (u32)(arg1 + 8) / 64 + (((arg1 + 8) & 0x3F) != 0);
    need = count << 6;
    base = arg0->f28;
    rd = base + *arg0->f30;
    wr = arg0->f20;
    if (rd < wr) {
        front = rd - base;
        back = arg0->f2C - wr;
    } else if (wr < rd) {
        back = rd - wr;
        front = 0;
    } else {
        front = rd - base;
        back = arg0->f2C - rd;
    }
    if (front != 0) {
        front -= 0x40;
    } else {
        back -= 0x40;
    }
    if (back + front < need) {
        return -1;
    }
    hdr = (s32 *)arg0->f20;
    func_0011A518(hdr, 0, 8);
    hdr[0] = arg1;
    hdr[1] = count;
    *arg2 = (u8 *)(hdr + 2);
    *arg4 = NULL;
    len = need < back ? need : back;
    arg0->f20 += len;
    *arg3 = len - 8;
    *arg5 = 0;
    if (arg0->f20 >= arg0->f2C) {
        rest = need < back ? 0 : need - back;
        arg0->f20 = arg0->f28;
        *arg5 = rest;
        if (rest != 0) {
            *arg4 = arg0->f28;
            arg0->f20 += rest;
        }
    }
    arg0->f4++;
    return 0;
}
