#include "common.h"

typedef struct Q {
    f32 f0, f4, f8, fC, f10, f14, f18, f1C, f20;
    u8 f24;
    char _p25[3];
    f32 f28;
    s32 f2C;
} Q;
extern s32 func_005052D0(s32 handle, f32 a, f32 b);
extern s32 func_00506978(s32 handle, f32 a, f32 b);

// Store the new position (x0, y0, x1, y1); when f24 or f28 is set and snap is 0, keep old - new in f14..f20 and set f0 to 1.0, otherwise clear them, move f2C with func_005052D0 / func_00506978 and set f0 to 0.
void func_004A19A0(Q *p, f32 x0, f32 y0, f32 x1, f32 y1, s32 snap)
{
    s32 active;

    active = 0;
    if (p->f24 != 0 || p->f28 != 0.0f) active = 1;
    if ((u8)active == 0 || snap != 0) {
        p->f14 = 0.0f;
        p->f18 = 0.0f;
        p->f1C = 0.0f;
        p->f20 = 0.0f;
        func_005052D0(p->f2C, x0, y0);
        func_00506978(p->f2C, x1, y1);
        p->f0 = 0.0f;
    } else {
        p->f14 = p->f4 - x0;
        p->f18 = p->f8 - y0;
        p->f1C = p->fC - x1;
        p->f20 = p->f10 - y1;
        p->f0 = 1.0f;
    }
    p->f4 = x0;
    p->f8 = y0;
    p->fC = x1;
    p->f10 = y1;
}
