/* Not matching yet: BYTES 14/212 (tools/try_func.py func_01EDD190 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_0011A370(u8 *, u8 *, s32);
extern s32 func_01ED5DD0(s32, s32, s32, void *);
extern s32 D_00169CD0;
extern s32 D_1BC9D0[];
extern s32 D_1BCBC8;
extern s32 D_21D994;
extern s32 D_21D998;

typedef struct {
    u8 buf[0x1D0];
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 tail[0x15];
    u8 pad[7];
} NetMsg;

s32 func_01EDD190(s32 a0, s32 a1, s32 a2, u8 *arg3) {
    NetMsg s;
    s32 n;

    s.f0 = *(s32 *)(arg3 + 0x0);
    s.f8 = *(s32 *)(arg3 + 0x4);
    s.fC = *(s32 *)(arg3 + 0x8);
    s.f10 = *(s32 *)(arg3 + 0xC);
    s.f4 = 0;
    func_0011A370(s.tail, arg3 + 0x10, 0x15);
    if (s.fC != 0) {
        n = D_21D998 - s.f0;
        n = (n >= 0x1D0) ? 0x1D0 : n;
        s.f4 = n;
        func_0011A370(s.buf, (u8 *)(D_21D994 + s.f0), n);
    }
    if (D_00169CD0 != 1) {
        s.f10 = -0x3C6;
    }
    if (D_1BCBC8 != 0) {
        ((void (*)(void *, s32))D_1BCBC8)(s.buf, D_1BC9D0[0]);
    }
    func_01ED5DD0(1, 0xA8, 0x1FC, s.buf);
    return 0x28;
}
