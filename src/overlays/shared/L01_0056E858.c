#include "common.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    u8 f20;
    u8 f21;
    u8 f22;
} Type1;

extern void *func_L00_005C8EB8(void *);

// Look up the record for arg0 and fill it with the three values, state 2, flag 1.
void func_L01_0056E858(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Type1 *p;

    p = func_L00_005C8EB8(arg0);
    if (arg0 != 0 && p != 0) {
        p->f0 = arg1;
        p->f4 = 0;
        p->f8 = arg2;
        p->fC = arg3;
        p->f10 = 0;
        p->f14 = 0;
        p->f18 = 0;
        p->f1C = 0;
        p->f20 = 0;
        p->f21 = 2;
        p->f22 = 1;
    }
}
