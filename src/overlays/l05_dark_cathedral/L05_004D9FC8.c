#include "common.h"

extern u8 *func_0046B930(s32 classId, s32 privateSize);
extern void func_0047B9B8(void *object, void *owner);
extern void func_00479820(void *, void *, s32, s32);
extern void func_00484098(u8 *);
extern void func_004844E0(u8 *, void *, s32);
extern void func_00488870(u8 *, f32, f32, f32, f32);
extern void func_004888E0(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_00488980(u8 *, f32, f32, f32);
extern s32 func_0045CB50(void);
extern void func_L00_0061E888(f32);
extern void func_L01_004E35D0(void *arg0);
extern void func_L01_00569EA0(void *arg0);
extern void func_L01_005917F0(void *obj, s32 v);
extern void func_L01_005B0B70(u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
s32 D_002221D4 = 1;
s32 D_00223B20 = 0;
extern s32 D_0039B7A8[];
extern s32 D_003A6F30[];
extern f32 D_003A6F48[];

/* Sets up a new vehicle-like object: spawns its helper object, fills in the tuning values and the state block, and scales the counters by the difficulty table. */
void func_L05_004D9FC8(u8 *obj) {
    u8 *s0;
    u8 *s1;
    u8 *s3;
    u8 *t;
    u8 *v1;
    u8 *arr;
    u8 *m;
    s32 p;
    s32 q;
    s32 v;
    s32 w;

    obj[0x30] = 0xFF;
    s0 = *(u8 **)(obj + 0xAC);
    *(u8 **)(s0 + 0x530) = func_0046B930(0x20BC, 0x80);
    s1 = s0 + 0x280;
    func_0047B9B8(*(u8 **)(s0 + 0x530), obj);
    func_00479820(obj, *(u8 **)(s0 + 0x530), 1, D_002221D4);
    func_00484098(obj);
    func_L01_005B0B70(obj, -1, -1, 5, -1, 0xFFFF, 0xFFFF, -1, -1);
    func_00488870(obj, 1.0f, 1.0f, 2.0f, 6.0f);
    func_004888E0(obj, 0.00555555569f, 0.00555555569f, 0.0833333358f, 0.166666672f, 0.0666666701f, 0.0666666701f, 0.183333337f);
    func_00488980(obj, 0.00775701925f, 0.00775701925f, 0.418879062f);
    t = s0 + 0x50;
    *(f32 *)(t + 0x14) = 2.0f;
    *(f32 *)(t + 0x10) = 2.5f;
    w = *(s32 *)(s0 + 0x50);
    w |= 2;
    w &= ~8;
    w &= ~0x10;
    w |= 0x101;
    *(s32 *)(s0 + 0x50) = w;
    func_004844E0(obj, D_0039B7A8, 0);
    v1 = s0 + 0x310;
    *(s16 *)(v1 + 0x1C) = 3;
    *(f32 *)(v1 + 0x44) = 2.25f;
    *(s16 *)(v1 + 0x1A) = 1;
    *(s32 *)(v1 + 0x30) = *(s32 *)(s0 + 0x534);
    *(f32 *)(v1 + 0x34) = 64.0f;
    *(f32 *)(v1 + 0x38) = 32.0f;
    *(s16 *)(s1 + 0x2C) = 8;
    s1[0x30] = 0x14;
    s1[0x32] = 0xE;
    v = *(s32 *)(s1 + 0x78);
    v &= ~0x100;
    v &= ~0x400;
    v &= ~0x20;
    v &= ~0x800000;
    *(f32 *)(s1 + 0x14) = 4.0f;
    s1[0x36] = 0;
    v &= ~0x2000000;
    s1[0x3C] = 1;
    *(s32 *)(s1 + 0x78) = v;
    s1[0x44] = 1;
    *(s16 *)(s0 + 0x3B4) = -0x40;
    if (*(s32 *)(s1 + 4) < 2) {
        *(s32 *)(s1 + 4) = 200;
        *(f32 *)(s0 + 0x280) = (f32)*(s32 *)(s0 + 0x284);
    }
    arr = s0 + 0x288;
    s3 = s0 + 0x410;
    m = s0 + 0x458;
    for (p = 0; p < 3; p++) {
        if (arr[p] < 2)
            arr[p] = 2;
    }
    if (s0[0x549] < 6) {
        *(f32 *)(s0 + 0x280) = (f32)D_003A6F30[s0[0x549]];
        *(s32 *)(s0 + 0x284) = D_003A6F30[s0[0x549]];
        if (func_0045CB50()) {
            *(f32 *)(s0 + 0x280) *= 4.0f;
            *(s32 *)(s0 + 0x284) *= 4;
        }
        for (q = 0; q < 3; q++) {
            arr[q] = (f32)arr[q] * D_003A6F48[s0[0x549]];
            arr[q] = arr[q] ? arr[q] : 1;
        }
    }
    *(s32 *)(s0 + 0x56C) = 0xA8C;
    func_L01_005917F0(obj, D_00223B20);
    func_L00_0061E888((f32)*(s32 *)(s1 + 4));
    *(f32 *)(s3 + 4) = 1.0f;
    *(s32 *)(s3 + 8) |= 4;
    *(u16 *)(obj + 0x36) |= 0x10;
    func_L01_00569EA0(m);
    if (*(s32 *)(s0 + 0x544) != -1)
        *(s32 *)(s0 + 0x554) = (s32)((f32)*(s32 *)(s0 + 0x544) * 60.0f);
    s0[0x54A] = 0;
    if (*(s32 *)(s0 + 0x540) == -1)
        *(s32 *)(s0 + 0x540) = *(s32 *)(s0 + 0x534);
    func_L01_004E35D0(obj);
}
