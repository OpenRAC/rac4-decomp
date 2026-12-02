/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"

extern void func_0011A370(u8 *, u8 *, s32);
extern void func_0011A518(void *, s32, s32);
extern void *(*D_0016AC68[])(s32);
extern void (*D_0016AC6C[])(u8 *);

/* Grows a buffer by 12 entries when the count has reached half the capacity. */
s32 func_01EE415C(u8 *arg0) {
    u32 cap = *(u32 *)(arg0 + 0x34);
    u32 ncap;
    u8 *buf;

    if (*(u32 *)(arg0 + 0x38) < cap * 2) {
        return 0;
    }
    ncap = cap + 12;
    *(u32 *)(arg0 + 0x34) = ncap;
    buf = (u8 *)D_0016AC68[0](ncap * 8);
    if (buf == 0) {
        return 1;
    }
    func_0011A518(buf, 0, *(s32 *)(arg0 + 0x34) * 8);
    func_0011A370(buf, *(u8 **)(arg0 + 0x40), *(s32 *)(arg0 + 0x38) * 4);
    D_0016AC6C[0](*(u8 **)(arg0 + 0x40));
    *(u8 **)(arg0 + 0x40) = buf;
    return 0;
}
