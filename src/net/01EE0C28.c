/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Sess Sess;
struct Sess {
    char _p0[0x8];
    s32 f8;
    char _pC[0xC];
    s32 f18;
    char _p1C[0x1F4];
    char f210[0x214];
    u8 f424;
};

extern void func_0011A370(u8 *, u8 *, s32);
extern s32 func_0011EAA0(void *, s32, void *);
extern void func_01EAE230(u8 *, u8 *, u32);
extern s32 func_01EE0980(Sess *, s32, u8 *, u8, u8 *, u32);
extern s32 D_00199F28[];
extern s32 D_0019A108[];
extern s32 D_0019A380[];

s32 func_01EE0C28(Sess *arg0, u8 arg1, u8 *arg2, u32 arg3) {
    u8 *s2;
    u8 *s6;
    u8 *base;
    u32 s0;
    s32 s4;
    u32 code;
    u32 len;
    u32 written;

    s32 r;

    s2 = (u8 *)arg0 + arg0->f18 + 0x424;
    code = arg0->f8;
    len = arg3;
    s6 = s2;
    switch (code) {
    case 3:
    case 4:
        s4 = 0x10;
        break;
    case 5:
        s4 = 0x14;
        break;
    default:
        s4 = 0x10;
        func_0011EAA0(D_00199F28, 0x53B, D_0019A108);
        break;
    }

    *s2 = arg1;
    s0 = len + s4;
    *++s2 = 3;
    *++s2 = 0;
    *++s2 = s0 >> 8;
    *++s2 = s0;
    s2++;
    s0 -= s4;
    func_0011A370(s2, arg2, len);
    base = s2;
    s2 += s0;
    r = func_01EE0980(arg0, 1, s2, *s6, base, s0);
    s2 += r;
    s0 += s4;
    written = s2 - base;
    s4 = s2 - s6;
    func_01EAE230((u8 *)arg0 + 0x210, base, s0);
    if (written != s0) {
        func_0011EAA0(D_00199F28, 0x562, D_0019A380);
    }
    arg0->f18 += s4;
    return s4;
}
