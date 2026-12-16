/* cflags: -fno-opt-stack */
#include "common.h"

typedef struct Type2 {
    u8 pad0[0x18];
    f32 f18;
    s32 f1C;
    s16 f20;
    u8 pad22[2];
    f32 f24;
    s16 f28;
    u8 pad2A[6];
    f32 f30;
    f32 f34;
} Type2;

typedef struct Type1 {
    void *f0;
    s32 *f4;
    s32 f8;
    u8 padC[4];
    s32 *f10;
    void *f14;
    s32 *f18;
    s32 f1C;
    s32 f20;
    u8 pad24[4];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    f32 f34;
    s32 f38;
    f32 f3C;
    s32 f40;
    s32 f44;
    Type2 *f48;
    s32 f4C;
    u8 pad50[8];
} Type1;

extern s32 *(*D_0016F7C0[])(s32, s32);

s32 func_0014A410(s32 arg0, void **arg1);
s32 func_0014B890(s32 **arg0, f32 arg1);
s32 func_00149168(s32 **arg0);
s32 func_00148978(void **arg0);
s32 func_00148D10(s32 **arg0);

// Allocates the object and its 0x38-byte settings block, creates each sub-object and sets the defaults; returns 1 on failure.
s32 func_0014E1E8__pal(Type1 **arg0, s32 arg1) {
    Type1 *p;
    Type2 *q;

    if (arg0 == NULL) {
        return 1;
    }
    *arg0 = NULL;
    p = (Type1 *)D_0016F7C0[0](1, 0x58);
    if (p == NULL) {
        return 1;
    }
    *arg0 = p;
    p->f40 = arg1;
    p->f44 = 1;
    q = (Type2 *)D_0016F7C0[0](1, 0x38);
    p->f48 = q;
    if (q == NULL) {
        return 1;
    }
    q->f18 = 1.0f;
    q->f1C = 0;
    q->f20 = 0;
    q->f24 = 1.0f;
    q->f28 = 0;
    q->f30 = 1.0f;
    q->f34 = 1.0f;
    if (func_0014A410(0x173, &p->f0) != 0) {
        return 1;
    }
    if (func_0014B890(&p->f4, 0.99f) != 0) {
        return 1;
    }
    p->f8 = 0;
    if (func_00149168(&p->f10) != 0) {
        return 1;
    }
    if (func_00148978(&p->f14) != 0) {
        return 1;
    }
    if (func_00148D10(&p->f18) != 0) {
        return 1;
    }
    p->f20 = 1;
    p->f1C = 0;
    p->f28 = 1;
    p->f30 = 0;
    p->f34 = 100.0f;
    p->f38 = 0;
    p->f3C = 100.0f;
    p->f4C = 0;
    return 0;
}
