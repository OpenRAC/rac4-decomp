#include "common.h"

extern void *func_L00_005C8EB8(void *);
extern s32 D_297680[];
extern s32 D_00222D14;

typedef struct {
    void *f0;
    void *f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s8 f20;
    s8 f21;
    s8 f22;
} Type1;

// Fill a record from the request at arg1 and store the slot and float back into arg1.
s32 func_L01_0056E8E0(void *arg0, u8 *arg1, void *arg2, f32 arg3) {
    Type1 *p;

    if (!arg2) {
        return 1;
    }
    if (*(s32 *)(arg1 + 0x14) != 0) {
        return 1;
    }
    p = func_L00_005C8EB8(arg2);
    if (!p) {
        return 1;
    }
    p->f0 = arg0;
    p->f4 = arg1;
    p->f10 = (*(s32 *)arg1 != -1) ? D_297680[*(s32 *)arg1] : 0;
    p->f14 = (*(s32 *)(arg1 + 4) != -1) ? (D_00222D14 + (*(s32 *)(arg1 + 4) << 8)) : 0;
    p->f1C = *(s32 *)(arg1 + 8);
    p->f20 = 1;
    p->f21 = 0;
    p->f22 = 0;
    *(void **)(arg1 + 0x14) = arg2;
    *(f32 *)(arg1 + 0x18) = arg3;
    return 1;
}
