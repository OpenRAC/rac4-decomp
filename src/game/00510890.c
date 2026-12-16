/* cflags: @divpad */
#include "common.h"

extern void func_004EE368(s32 arg0, f32 *x, f32 *y, f32 a, f32 b, f32 c, f32 d);
extern f32 D_00220AE4;
extern f32 D_00220AE8;

/* Interpolates a point inside arg1's rect by arg0's +0x14/+0x18 weights, sizes it via func_004EE368, and writes the 4 edges to arg2. */
void func_00510890(u8 *arg0, f32 *arg1, f32 *arg2) {
    f32 size[2];
    f32 cx = (arg1[2] - arg1[0]) * *(f32 *)(arg0 + 0x14) + arg1[0];
    f32 cy = (arg1[3] - arg1[1]) * *(f32 *)(arg0 + 0x18) + arg1[1];
    f32 w;
    f32 h;

    size[0] = 1.0f;
    size[1] = 1.0f;
    func_004EE368(*(s32 *)(arg0 + 0x4C), &size[0], &size[1], *(f32 *)(arg0 + 0x1C), *(f32 *)(arg0 + 0x20), *(f32 *)(arg0 + 0x40), *(f32 *)(arg0 + 0x44));
    w = size[0];
    w = w / D_00220AE4;
    h = size[1];
    h = h / D_00220AE8;
    size[0] = w;
    size[1] = h;
    arg2[0] = cx - w * 0.5f;
    arg2[2] = cx + w * 0.5f;
    arg2[1] = cy - h * 0.5f;
    arg2[3] = cy + h * 0.5f;
}
