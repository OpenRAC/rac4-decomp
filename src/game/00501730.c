#include "common.h"

typedef struct {
    s32 f0;
    u8 ***f4;
} Type1;

extern s32 func_004FF8E0(u8 **a0);
extern void *func_005010E0(void);
extern s32 func_00503EE0(void *context, u32 id, f32 time);
extern s32 func_00505AD8(s32 a);
extern s32 func_00505B20(void);

extern Type1 D_222038[];

/* Switches to context arg1 (or current if negative), invokes func_00503EE0 on the context's object, and restores the prior context. */
void func_00501730(u32 *arg0, s32 arg1, f32 arg2) {
    s32 saved;
    Type1 *mgr;
    s32 idx;
    u8 ***arr;
    u8 **entry;

    if (*arg0 != 0) {
        if (arg1 < 0) {
            arg1 = func_00505B20();
        }
        saved = func_00505B20();
        func_00505AD8(arg1);
        mgr = (D_222038[0].f4 != 0) ? D_222038 : (Type1 *)func_005010E0();
        idx = func_00505B20();
        arr = mgr->f4;
        if (arr != 0 && (u32)idx < 8) {
            entry = *(u8 ***)((u32)arr + (idx << 2));
        } else {
            entry = 0;
        }
        func_00503EE0((void *)func_004FF8E0(entry), *arg0, arg2);
        func_00505AD8(saved);
    }
}
