#include "common.h"

typedef struct {
    s32 f0;
    u8 ***f4;
} Type1;

extern s32 func_004FF8E0(u8 **a0);
extern void *func_005010E0(void);
extern s32 func_00501810(void);
extern s32 func_00502940(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 func_00505AD8(s32 a);
extern s32 func_00505B20(void);
extern Type1 D_222038[];

/* Lazily create *a0, switch to context a2 (current one if negative), look up entry by index and start it, then restore the context */
void func_00501638(s32 *a0, s32 a1, s32 a2) {
    s32 old;
    Type1 *t;
    s32 i;
    u8 **x;

    if (*a0 == 0) *a0 = func_00501810();
    if (a2 < 0) a2 = func_00505B20();
    old = func_00505B20();
    func_00505AD8(a2);
    if (D_222038[0].f4 != 0) {
        t = D_222038;
    } else {
        t = func_005010E0();
    }
    i = func_00505B20();
    if (t->f4 != 0 && (u32)i < 8) x = *(u8 **)((u32)t->f4 + (i << 2)); else x = 0;
    func_00502940(func_004FF8E0(x), 0, a1, 0, 0, *a0);
    func_00505AD8(old);
}
