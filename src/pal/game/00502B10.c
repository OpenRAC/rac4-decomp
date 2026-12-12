/* cflags: @divpad */
#include "common.h"

extern void func_005029F8(void);
extern void func_004579D8(f32 *width, f32 *height, s32 mode);

extern s32 D_001D3FC0[];

f32 D_00220B5C = 1.0f;
f32 D_00220B60 = 1.0f;
f32 D_00220B64 = 0.0f;
f32 D_00220B68 = 0.0f;
f32 D_00220B6C = 0.0f;
f32 D_00220B70 = 0.0f;
f32 D_00220B74 = 0.0f;
f32 D_00220B78 = 0.0f;
f32 D_00220B7C = 1.0f;
f32 D_00220B80 = 1.0f;
f32 D_00220B84 = 0.0f;
f32 D_00220B88 = 0.0f;
f32 D_00220B94 = 1.0f;
f32 D_00220B98 = 1.0f;

/* Reset the display transform and normalize the measured text size. */
void func_00502A38(s32 mode)
{
    f32 size[2];

    D_00220B64 = 0.0f;
    D_00220B5C = 1.0f;
    D_00220B60 = 1.0f;
    D_00220B68 = 0.0f;
    switch (mode) {
    case 0:
        D_00220B84 = D_00220B6C = 512.0f;
        D_00220B88 = D_00220B70 = 416.0f;
        break;
    case 1:
        D_00220B84 = D_00220B6C = 512.0f;
        D_00220B88 = D_00220B70 = 448.0f;
        break;
    }
    func_005029F8();
    size[1] = size[0] = 0.0f;
    func_004579D8(&size[0], &size[1], 1);
    D_00220B94 = size[0] / D_00220B70;
    D_00220B98 = (size[1] + size[0] * 0.5f) / D_00220B70;
}

void func_00502B10(void)
{
    f32 x = D_001D3FC0[0];
    f32 y = D_001D3FC0[1];
    D_00220B6C = x;
    D_00220B70 = y;
    D_00220B7C = x / D_00220B74 * D_00220B5C;
    D_00220B80 = y / D_00220B78 * D_00220B60;
    func_005029F8();
}
