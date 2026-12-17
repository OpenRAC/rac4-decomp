#include "common.h"
#include "vu0.h"

typedef struct {
    u8 v;
} Bool8;

extern s32 func_L01_00571BD0(s32, s32, u16 *);
extern s32 func_L01_00573938(u16, f32 *, vu0_q *, s32);

s32 func_L01_0056ED38(vu0_q arg0, vu0_q *arg1) {
    u16 sp0 = 0x801;
    f32 sp4;
    vu0_q sp10 = arg0;
    Bool8 s0;
    vu0_q v = *arg1;
    f32 fy = vec_y(v) * 0.5f + 0.5f;
    f32 fx = vec_x(v) * 0.5f + 0.5f;
    s32 iy = (s32)fy;
    s32 ix = (s32)fx;

    s0.v = 0;
    if (func_L01_00571BD0((ix & 0x3F) | ((iy & 0x3F) << 6), ix + (iy << 9), &sp0) != 0) {
        s32 t;
        s0.v = (t = func_L01_00573938(sp0, &sp4, &sp10, 0) != 0);
    }
    if (s0.v) {
        return (sp4 <= 1.0f) ? 1 : 0;
    }
    return 1;
}
