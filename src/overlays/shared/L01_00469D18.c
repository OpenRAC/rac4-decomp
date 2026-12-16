/* cflags: -O2 -G8 */
#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x9C];
    s32 f9C;
    u8 padA0[0x400];
    u128 f4A0;
    u8 pad4B0[0x55];
    u8 f505;
} Inner469D18;

typedef struct {
    u8 pad0[0x10];
    u128 f10;
    u8 pad20[0x14];
    u16 f34;
    u8 pad36[0x76];
    Inner469D18 *fAC;
    u8 padB0[0x40];
    u128 fF0;
} Arg469D18;

typedef struct {
    f32 f0;
    f32 f4;
    u8 pad8[4];
    union {
        u8 b;
        s32 i;
    } fC;
    u128 f10;
} Msg469D18;

void func_L01_00468D48(Arg469D18 *);
void func_L01_004696B0(Arg469D18 *);
void func_L01_00469AF8(void);
void func_L01_005ABD28(Arg469D18 *, f32, f32);
s32 func_00480FB8(Arg469D18 *, s32, void (*)(void), s32, s32, s32, f32);
void func_00473A88(Arg469D18 *, s32, s32);
void func_L01_005B0B70(Arg469D18 *, s32, s32, s32, s32, s32, s32, s32, s32);

void func_L01_00469D18(Arg469D18 *arg0, s32 arg1, Msg469D18 *arg2) {
    Inner469D18 *s3 = arg0->fAC;
    func_L01_00468D48(arg0);
    switch (arg1) {
        case 1:
            if (arg2->fC.b != 0) {
                func_L01_004696B0(arg0);
            }
            func_L01_005ABD28(arg0, arg2->f0 * 0.016666668f, arg2->f4 * 0.016666668f);
            func_00480FB8(arg0, 0xD, func_L01_00469AF8, 0, 0, 0, 8.5f);
            func_00473A88(arg0, 1, 1);
            break;
        case 0:
            func_L01_005ABD28(arg0, arg2->f0 * 0.016666668f, arg2->f4 * 0.016666668f);
            func_00480FB8(arg0, 0xD, func_L01_00469AF8, 0, 0, 0, 8.5f);
            s3->f9C = arg2->fC.i;
            func_00473A88(arg0, 1, 1);
            break;
        case 2:
            s3->f4A0 = *(u128 *)arg2;
            func_00473A88(arg0, 10, 4);
            break;
        case 5:
            arg0->f10 = *(u128 *)arg2;
            arg0->fF0 = arg2->f10;
            arg0->f34 = (arg0->f34 & 0xFF7F) | 0x800;
            s3->f505 = 1;
            func_L01_005B0B70(arg0, 0x1A, 7, 4, -1, 0xFFFF, 0xFFFF, -1, -1);
            func_00473A88(arg0, 2, -1);
            break;
    }
}
