/* cflags: @divpad */
#include "common.h"

extern s32 func_00453538(u16 *);
extern f32 func_004756D0(f32, f32, f32);
extern void func_L01_00473B28(void *, f32, f32);
extern void func_00473A88(void *, s32, s32);
extern void func_0046BDD0(void *);

void func_L01_004737A0(u8 *arg0) {
    switch (arg0[0x20]) {
    case 0:
        {
            u8 v = arg0[0xBE];
            s32 enter;
            if ((v ^ 1) & 1) {
                enter = 1;
                arg0[0xBE] = v | 1;
            } else {
                enter = 0;
            }
            if (enter) {
                *(u16 *)(arg0 + 0x6A) = 6;
            }
        }
        func_00453538((u16 *)(arg0 + 0x6A));
        func_L01_00473B28(arg0, 4.0f, func_004756D0(10.0f, 0.0f, (f32)*(u16 *)(arg0 + 0x6A) / 6.0f));
        if (*(u16 *)(arg0 + 0x6A) == 0) {
            func_00473A88(arg0, 1, -1);
        }
        break;
    case 1:
        {
            u8 v = arg0[0xBE];
            s32 enter;
            if ((v ^ 1) & 1) {
                enter = 1;
                arg0[0xBE] = v | 1;
            } else {
                enter = 0;
            }
            if (enter) {
                *(u16 *)(arg0 + 0x6A) = 0x28;
            }
        }
        func_00453538((u16 *)(arg0 + 0x6A));
        {
            f32 t = (f32)*(u16 *)(arg0 + 0x6A)
/ 40.0f;
            f32 a = func_004756D0(10.0f, 4.0f, t);
            func_L01_00473B28(arg0, a, func_004756D0(1.0f, 10.0f, t));
            arg0[0x23] = (u8)(s32)(t * 128.0f);
            if (*(u16 *)(arg0 + 0x6A) == 0) {
                func_0046BDD0(arg0);
            }
        }
        break;
    }
}
