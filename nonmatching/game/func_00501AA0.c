/* SIZE ours 120 / disc 100. Reusing the existing definitions changes the external float accesses from GP-relative to absolute. */
/* cflags: @divpad */
/* venv/Scripts/python.exe -B tools/check_func.py --version us func_00501AA0 nonmatching/game/func_00501AA0.c --diff */
#include "common.h"

extern s32 D_001D3F40[];
extern void func_00501988(void);

extern f32 D_00220AC4, D_00220AC8, D_00220ADC, D_00220AE0;
extern f32 D_00220AD4, D_00220AD8;

f32 D_00220AE4 = 1.0f, D_00220AE8 = 1.0f;

/* Update the display dimensions and calculate the scaled viewport factors. */
void func_00501AA0(void)
{
    f32 x = D_00220ADC;
    f32 width = D_001D3F40[0];
    f32 height = D_001D3F40[1];
    f32 y = D_00220AE0;
    f32 scaleX = (width / x) * D_00220AC4;
    f32 scaleY = (height / y) * D_00220AC8;

    D_00220AD4 = width;
    D_00220AD8 = height;
    D_00220AE4 = scaleX;
    D_00220AE8 = scaleY;
    func_00501988();
}
