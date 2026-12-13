/* cflags: @divpad */
#include "common.h"
#include "pal/display_00206AC0.h"
extern Display D_00206A40;

typedef struct Fade {
    s16 start;
    s16 now;
    s16 active;
    s16 pad06;
    f32 from;
    f32 to;
    u8 pad10[8];
    s32 enabled;
    s32 flash;
} Fade;

extern s32 D_00222B10;
extern void func_0044DE80(u64, s64, s64, u64);
extern void func_00449E98(s32, s32, s32, s32, u64);
extern void func_L01_00405D60(void *, s32, f32, f32, f32, f32, f32, s32);

void func_L01_00405BD0(u8 *obj) {
    Fade *p;
    s32 d;
    f32 t;

    p = *(Fade **)(obj + 0xAC);
    if (p->now - p->start < 2 && p->active != 0 && p->flash != 0) {
        func_0044DE80((u64)&D_00222B10, 66, 72, 0);
        func_00449E98(0, D_00206A40.height, 0, D_00206A40.width, (s32)0x80808080);
    }
    if (p->enabled != 0) {
        d = p->now - p->start;
        if (d < 10) {
            f32 t1 = (f32)d / 10.0f;
            func_L01_00405D60(obj + 0x10, 0x3B, p->from + (p->to - p->from) * t1, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if ((u16)(p->start - 0x2E) < 4) {
            f32 t2 = (f32)(p->start - 0x2D) / 10.0f;
            func_L01_00405D60(obj + 0x10, 0x3B, p->from + (p->to - p->from) * t2, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
}
