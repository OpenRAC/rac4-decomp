/* cflags: @divpad */
#include "common.h"

extern s32 D_001D3F40[];
f32 D_00220AC4 = 0.0f;
f32 D_00220AC8 = 0.0f;
f32 D_00220AD4 = 0.0f;
f32 D_00220AD8 = 0.0f;
f32 D_00220ADC = 0.0f;
f32 D_00220AE0 = 0.0f;
f32 D_00220AE4 = 0.0f;
f32 D_00220AE8 = 0.0f;
extern void func_00501988(void);

void func_00501AA0(void)
{
    f32 x = D_001D3F40[0];
    f32 y = D_001D3F40[1];
    D_00220AD4 = x;
    D_00220AD8 = y;
    D_00220AE4 = x / D_00220ADC * D_00220AC4;
    D_00220AE8 = y / D_00220AE0 * D_00220AC8;
    func_00501988();
}
