/* cflags: -mno-split-addresses */
#include "common.h"

extern s32 func_004FF8E0(u8 **a0);
extern void *func_005010E0(void);
extern s32 func_00501810(void);
extern s32 func_00502940(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void func_00505AD8(s32 a);
extern s32 func_00505B20(void);

extern s32 D_222038[];

void func_00501638(s32 *arg0, s32 arg1, s32 arg2) {
    s32 s0;
    s32 temp_s2;
    s32 *p;
    s32 *t;
    s32 v;
    s32 idx;
    s32 a;

    s0 = arg2;
    if (*arg0 == 0) {
        *arg0 = func_00501810();
    }
    if (s0 < 0) {
        s0 = func_00505B20();
    }
    temp_s2 = func_00505B20();
    func_00505AD8(s0);

    t = D_222038;
    if (t[1] != 0) {
        p = t;
    } else {
        p = (s32 *)func_005010E0();
    }
    idx = func_00505B20();
    v = p[1];
    if (v != 0 && (u32)idx < 8U) {
        a = *(s32 *)(v + ((u32)idx << 2));
    } else {
        a = 0;
    }
    func_00502940(func_004FF8E0((u8 **)a), 0, arg1, 0, 0, *arg0);
    func_00505AD8(temp_s2);
}
