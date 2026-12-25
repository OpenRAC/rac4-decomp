#include "common.h"

extern void func_00506D68(void *);
extern void func_L00_005E75B0(void *, s32, s32, f32);
extern void func_L00_005F9BC0(void *);
extern void func_L00_005FA008(void *, void *, s32);
extern void func_L00_005FE398(void *, f32, f32, f32, f32);
extern void func_L00_005FE408(void *, f32, f32, f32, f32, f32, f32, f32);
extern void func_L00_005FE4A8(void *, f32, f32, f32);
extern void func_L01_00569EA0(void *arg0);
extern void func_L01_005917F0(void *, s32);
extern void func_L01_005B0B70();
extern s32 func_L01_005B4FE8(void *object, s32 arg1, s32 arg2);
extern s32 D_223DA0;
extern s32 D_39FCE8[];
f32 D_00222700 = 3.5f;

// Initialise the object and its linked state block.
void func_L01_00506568(void *object) {
    u8 *obj = object;
    u8 *p = *(u8 **)(obj + 0xAC);
    s32 i, fl, end, qi;
    u8 minimum;
    u8 *s0, *s3;
    u8 *q, *a;
    u8 *r;

    obj[0x30] = 0xFF;
    *(s16 *)(obj + 0x32) = 0xFF;
    for (i = 1; i < 0x21; i++) {
        func_L01_005B4FE8(obj, i, 0);
    }
    *(s32 *)(p + 0x52C) = 0;
    func_L01_005B0B70(obj, 0x10, -1, 1, -1, 0xFFFF, 0xFFFF, -1, -1);
    if (obj[0x54] != 1) {
        func_L00_005E75B0(obj, 1, 0, 0.0f);
    }
    func_L00_005F9BC0(obj);
    func_L00_005FE398(obj, 1.0f, 1.0f, 2.0f, 6.0f);
    func_L00_005FE408(obj, 0.0055555556900799274f, 0.0055555556900799274f, 0.0833333358168602f, 0.15000000596046448f, 0.13333334028720856f, 0.06666667014360428f, 0.18333333730697632f);
    func_L00_005FE4A8(obj, 0.007757019251585007f, 0.007757019251585007f, 0.41887906193733215f);
    a = p + 0x50;
    *(f32 *)(a + 0x10) = 1.5f;
    *(f32 *)(a + 0x14) = 0.25f;
    *(s32 *)(p + 0x50) = ((*(s32 *)(p + 0x50) | 2) & ~8) | 0x101;
    func_L00_005FA008(obj, D_39FCE8, 0);
    r = p + 0x280;
    q = p + 0x310;
    *(s16 *)(q + 0x1C) = 3;
    *(s16 *)(q + 0x1A) = 1;
    *(f32 *)(q + 0x44) = 2.25f;
    *(s32 *)(q + 0x30) = *(s32 *)(p + 0x490);
    *(s16 *)(r + 0x2C) = 8;
    *(u8 *)(r + 0x30) = 0x14;
    *(u8 *)(r + 0x32) = 0xE;
    D_00222700 = 3.5f;
    *(f32 *)(r + 0x14) = 3.5f;
    fl = *(s32 *)(r + 0x78);
    fl &= ~0x100;
    fl &= 0xFF7FFFFF;
    fl &= ~0x400;
    fl &= ~0x20;
    fl &= 0xFDFFFFFF;
    *(s32 *)(r + 0x78) = fl;
    *(u8 *)(r + 0x36) = 0;
    *(u8 *)(r + 0x3C) = 1;
    *(u8 *)(r + 0x44) = 1;
    if (*(s32 *)(r + 4) < 2) {
        *(s32 *)(r + 4) = 200;
        *(f32 *)(p + 0x280) = (f32)*(s32 *)(p + 0x284);
    }
    s0 = p + 0x3F0;
    s3 = p + 0x438;
    minimum = 2;
    qi = (s32)p + 0x288;
    end = (s32)s3 - 0x1AD;
    do {
        if (*(u8 *)qi < minimum) *(u8 *)qi = minimum;
        qi++;
    } while (qi < end);
    func_L01_005917F0(obj, D_223DA0);
    *(f32 *)(s0 + 4) = 1.0f;
    *(s32 *)(s0 + 8) |= 4;
    *(u16 *)(obj + 0x36) |= 0x10;
    func_L01_00569EA0(s3);
    func_00506D68(obj);
}
