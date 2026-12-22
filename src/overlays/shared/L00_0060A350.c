/* cflags: @divpad */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    f32 f8;
    f32 fC;
    s32 f10;
} Sub60A350;

typedef struct {
    u8 pad00[3];
    u8 f3;
    u32 f4;
    s8 f8;
    u8 pad09[0x17];
    Sub60A350 f20;
} Obj60A350;

s32 D_0021EC8C = 0;
extern s32 func_004534D0(Sub60A350 *);
extern void func_00490AC8(Obj60A350 *);
extern f32 func_00453B10(f32, f32);

void func_L00_0060A350(Obj60A350 *s1)
{
    Sub60A350 *s0 = &s1->f20;
    f32 angle;
    s32 t;
    s32 dur;
    u32 alpha;

    if (func_004534D0(s0)) {
        func_00490AC8(s1);
        return;
    }

    angle = func_00453B10(s0->fC, s0->f8);
    s0->fC = angle;
    t = s0->f0;
    s1->f8 = (s32)((angle * 128.0f) / 3.1415927f) - 0x80;
    dur = D_0021EC8C;

    {
        s32 a;
        if (t > (dur * 3) / 4) {
            a = (s0->f10 * (dur - t)) / (dur / 4);
            alpha = (u32)a << 24;
        } else if (t < dur / 4) {
            a = (s0->f10 * t) / (dur / 4);
            alpha = (u32)a << 24;
        } else {
            alpha = (u32)s0->f10 << 24;
        }
    }
    if (s1->f3 == 0x48) {
        s1->f4 = alpha + 0x004F4F4F;
    } else {
        s1->f4 = alpha + 0x007F7F7F;
    }
}
