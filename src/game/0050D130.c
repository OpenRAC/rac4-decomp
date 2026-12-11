#include "common.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    s32 f10;
    s32 f14;
} Type1;

typedef struct {
    s32 f0[6];
    void (*f18)(void *, void *, void *);
} Type2;

typedef struct {
    s32 f0[6];
    void (*f18)(void *, void *);
} Type3;

typedef struct {
    s32 f0;
    s32 f4;
    Type2 *f8;
} Type4;

typedef struct {
    s32 f0;
    s32 f4;
    Type3 *f8;
    u32 fC;
} Type5;

typedef struct {
    u8 f0[0x40];
    Type5 *f40[0x69];
    Type4 *f1E4;
    s32 f1E8;
    s32 f1EC;
    f32 f1F0;
    f32 f1F4;
    f32 f1F8;
    f32 f1FC;
} Type6;

// Compute sub-rect and dispatch callback to handler or active children.
s32 func_0050D130(Type6 *arg0, Type1 *arg1) {
    Type1 sp0;
    f32 w;
    f32 h;
    s32 i;

    w = arg1->f8 - arg1->f0;
    h = arg1->fC - arg1->f4;
    sp0 = *arg1;
    sp0.f0 = w * arg0->f1F0 + arg1->f0;
    sp0.f4 = h * arg0->f1F4 + arg1->f4;
    sp0.f8 = w * arg0->f1F8 + arg1->f0;
    sp0.fC = h * arg0->f1FC + arg1->f4;

    if (arg0->f1E4 != NULL) {
        arg0->f1E4->f8->f18(arg0->f1E4, &sp0, arg0->f40);
    } else {
        for (i = 0; i < arg0->f1E8; i++) {
            Type5 *item = arg0->f40[i];
            if (item->fC & 1) {
                if (!(item->fC & 0x10000)) {
                    item->f8->f18(item, arg1);
                }
            }
        }
    }

    return 1;
}
