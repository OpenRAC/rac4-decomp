/* cflags: -G0 */
#include "common.h"

typedef struct Frame {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    u8 f24[4];
    f32 f28;
    u8 f2C[8];
} Frame;

extern u8 D_00307028;
extern Frame D_0030702C[];
extern Frame D_003071D8[];
extern void func_004984D8(s32, f32 *, f32 *);

/* Gives a box a new rectangle, converting between player and full-screen coordinates, and starts
   an animation from the current one when it is visible; otherwise sets it at once. */
void func_0049CCF8(s32 index, s32 slot, s32 mode, f32 x, f32 y, f32 w, f32 h)
{
    Frame *p;
    f32 offset[2];

    if (index == 4) {
        p = &D_0030702C[slot];
    } else {
        Frame *standard = &D_003071D8[slot];

        p = (Frame *)((index << 9) + (u32)standard);
    }
    if (mode != D_00307028) {
        func_004984D8(index, &offset[0], &offset[1]);
        if (mode != 0) {
            x -= offset[0];
            y -= offset[1];
        } else if (D_00307028 != 0) {
            x += offset[0];
            y += offset[1];
        }
    }
    if (p->f28 > 0.0f) {
        p->f14 += p->f4;
        p->f18 += p->f8;
        p->f1C += p->fC;
        p->f20 += p->f10;
        p->f0 = 0.0f;
        p->f4 = x - p->f14;
        p->f8 = y - p->f18;
        p->fC = w - p->f1C;
        p->f10 = h - p->f20;
    } else {
        p->f0 = 1.0f;
        p->f18 = y;
        p->f1C = w;
        p->f20 = h;
        p->f4 = 0.0f;
        p->f8 = 0.0f;
        p->fC = 0.0f;
        p->f10 = 0.0f;
        p->f14 = x;
    }
}
