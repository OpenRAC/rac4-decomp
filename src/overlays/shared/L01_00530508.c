#include "common.h"

#include "vu0.h"

extern s32 func_L00_005E60D0(s32, s32);
extern f32 func_L00_005E6118(f32, f32);
extern f32 func_L00_005E6170(f32, f32);
extern f32 func_L00_005E61D0(void);
extern vu0_q func_L00_005EC1D0(f32, f32);
extern u8 D_22D510[];

// Take the first free 0x50-byte record of D_22D510 and fill it in from the arguments; return if the table is full.
void func_L01_00530508(s32 arg0, vu0_q *arg1, s32 arg2) {
    u8 *s0 = D_22D510;
    u8 *end = s0 + 0x2800;
    vu0_q v;
    s32 temp;

    for (;;) {
        if (*(s32 *)(s0 + 0x44) == 0) {
            *(s32 *)(s0 + 0x30) = arg2;
            *(s32 *)(s0 + 0x44) = arg0;
            v = *arg1;
            qzero(s0 + 0x10);
            *(vu0_q *)s0 = v;
            *(vu0_q *)(s0 + 0x10) = func_L00_005EC1D0(0.0833333358f, 0.166666672f);
            *(s32 *)(s0 + 0x38) = 0x800000;
            *(f32 *)(s0 + 0x20) = func_L00_005E6118(0.100000001f, 0.300000012f);
            *(f32 *)(s0 + 0x24) = func_L00_005E6118(0.400000006f, 0.5f);
            temp = func_L00_005E60D0(0x19, 0x28);
            *(s32 *)(s0 + 0x3C) = temp;
            *(s32 *)(s0 + 0x40) = temp;
            *(f32 *)(s0 + 0x2C) = func_L00_005E61D0();
            *(f32 *)(s0 + 0x28) = func_L00_005E6170(180.0f, 360.0f) * 0.0174532924f * 0.0166666675f;
            return;
        }
        s0 += 0x50;
        if ((s32)s0 >= (s32)end) {
            return;
        }
    }
}
