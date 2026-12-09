#include "common.h"

/* Writes a 1.2f default, then asks for 6 handles when the stored value is under 1.0. */
extern f32 D_222A50;
extern f32 D_0021E85C;
void func_L00_005B0318(s32, s32);

void func_L01_00631C70(void)
{
    D_0021E85C = 1.2f;
    if (D_222A50 < 1.0f) {
        func_L00_005B0318(6, 1);
    }
}
