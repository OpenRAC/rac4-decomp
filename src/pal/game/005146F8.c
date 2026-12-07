/* cflags: @divpad */
#include "common.h"

typedef struct {
    u8 pad0[0x10];
    u8 f10;
} Type3;

typedef struct {
    u8 pad0[0x40];
    Type3 *f40;
} Type2;

typedef struct {
    u8 pad0[0x640];
    f32 f640;
    s32 f644;
    u8 pad648[0x10];
    f32 f658;
    u8 pad65C[0x2EF0 - 0x65C];
    Type2 *f2EF0;
} Type1;

extern f32 func_004757A0(f32 *current, f32 target, f32 step);

void func_005146F8(Type1 *p, f32 x, f32 span, f32 scale, f32 step) {
    f32 d;
    f32 target;

    if (p->f658 < x) {
        d = x - p->f658;
    } else {
        d = x + ((f32)p->f644 * 0.5f * (f32)p->f2EF0->f40->f10 - p->f658);
    }
    if (0.0f < span) {
        target = scale * d * (f32)p->f644 / span;
        if (step == -1.0f) {
            p->f640 = target;
        } else {
            func_004757A0(&p->f640, target, step);
        }
    }
}
