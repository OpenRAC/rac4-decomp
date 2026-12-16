/* cflags: @divpad */
#include "common.h"

typedef struct Type1 {
    u8 _p0[0x14];
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    u8 _p24[0x40 - 0x24];
    f32 f40;
    f32 f44;
    u8 _p48[0x4C - 0x48];
    s32 f4C;
} Type1;

extern f32 D_00220B7C;
extern f32 D_00220B80;

extern void func_004EF3B0(s32, f32 *, f32 *, f32, f32, f32, f32);

/* Writes to out a box centred on a point of rect, using the frontend size hook. */
void func_00511968(Type1 *p, f32 *rect, f32 *out)
{
    f32 size[2];
    f32 x = (rect[2] - rect[0]) * p->f14 + rect[0];
    f32 y = (rect[3] - rect[1]) * p->f18 + rect[1];

    size[0] = 1.0f;
    size[1] = 1.0f;
    func_004EF3B0(p->f4C, &size[0], &size[1], p->f1C, p->f20, p->f40, p->f44);
    size[0] = size[0] / D_00220B7C;
    size[1] = size[1] / D_00220B80;
    out[0] = x - size[0] * 0.5f;
    out[1] = y - size[1] * 0.5f;
    out[2] = x + size[0] * 0.5f;
    out[3] = y + size[1] * 0.5f;
}
