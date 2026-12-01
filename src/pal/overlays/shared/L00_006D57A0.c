/* cflags: @divpad */
#include "common.h"

typedef struct Timer {
    u8 pad0[0x14];
    f32 x14;
    u8 pad18[0x18];
    s32 x30;
    u8 pad34[4];
    s32 x38;
} Timer;

typedef struct Obj {
    u8 pad0[0x2FB8];
    u8 x2FB8;
    u8 pad2FB9[3];
    f32 x2FBC;
} Obj;

extern Timer D_00171BC0;
extern void func_L00_006D5840(void);

void func_L00_006D57A0(Obj *o) {
    Timer *t;
    f32 d;

    t = &D_00171BC0;
    if (t->x38 == 0) {
        func_L00_006D5840();
    }
    d = t->x14 - (f32)t->x30;
    o->x2FBC = d / (f32)t->x38;
    if (o->x2FB8 != 0) {
        o->x2FBC = 1.0f;
    }
    if ((f32)t->x38 <= d) {
        o->x2FB8 = 1;
    }
}

