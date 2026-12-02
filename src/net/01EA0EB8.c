/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { u32 a; u32 b; } Type1;
typedef struct { char _p0[0x14]; s32 (*f14)(s32, u16 *); char _p18[0x2C]; s32 (*f44)(s32, u16, u16, void *); s32 (*f48)(s32, s32, u16, void *, u16, void *); } NetOps;
typedef struct { char _p0[0x4C]; s32 (*f4C)(s32, Type1, u16, void *); char _p50[0x34]; u16 f84; } Iface;
typedef struct { char _p0[0x14]; s32 f14; } Ctx_2c;
extern s32 func_01EA4F08(s8 arg0, u16 *arg1);
extern s32 func_01EA0E50(u8 *arg0, u32 *arg1, u32 arg2);
extern s32 func_01EA42D8(s32);
extern Type1 func_01EA48D8(u8 *arg0);
extern Ctx_2c *D_00167EFC[];
extern NetOps *D_00167F3C[];
extern Iface *D_00167F40[];

// Looks up the entry for arg0 through the callbacks in D_00167F3C and stores the result in arg2; returns the entry's value.
s32 func_01EA0EB8(s8 arg0, u8 *arg1, u8 *arg2, void *arg3) {
    u8 buf[0x20];
    u16 sp20;
    u16 sp22;
    s32 var;
    s32 s0;
    u32 v;
    NetOps **tbl;

    sp22 = 0xFFFE;
    sp20 = 0;
    var = func_01EA4F08(arg0, &sp20);
    *(s32 *)arg2 = var;
    tbl = D_00167F3C;
    if (var != 0) {
        return var;
    }
    s0 = tbl[0]->f14(*(s32 *)(arg1 + 0x474), &sp22);
    v = *(u32 *)(arg2 + 4);
    if (v == 0xFFFF) {
        s0 = D_00167F40[0]->f4C(D_00167EFC[0]->f14, func_01EA48D8(arg1), D_00167F40[0]->f84, arg3);
    } else if (v == 0x100) {
        func_01EA0E50(buf, (u32 *)(arg2 + 8), *(u32 *)(arg2 + 0x2C));
        s0 = tbl[0]->f48(*(s32 *)(arg1 + 0x474), 0, *(u16 *)(arg2 + 0x2C), buf, sp20, arg3);
    } else if (v != sp22) {
        s0 = tbl[0]->f44(*(s32 *)(arg1 + 0x474), *(u16 *)(arg2 + 4), sp20, arg3);
    }
    *(s32 *)arg2 = func_01EA42D8(s0);
    return s0;
}
