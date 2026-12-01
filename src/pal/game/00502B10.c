/* cflags: @divpad */
#include "common.h"

extern s32 D_001D3FC0[];
f32 D_00220B5C = 0.0f;
f32 D_00220B60 = 0.0f;
f32 D_00220B6C = 0.0f;
f32 D_00220B70 = 0.0f;
f32 D_00220B74 = 0.0f;
f32 D_00220B78 = 0.0f;
f32 D_00220B7C = 0.0f;
f32 D_00220B80 = 0.0f;
extern void func_005029F8(void);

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

