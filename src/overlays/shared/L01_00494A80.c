#include "common.h"

extern s32 func_00472560(s32);
extern void func_00484098(u8 *);
extern s32 func_00488870(u8 *, f32, f32, f32, f32);
extern s32 func_004888E0(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_00488980(u8 *, f32, f32, f32);
extern void func_004844E0(u8 *, u64 *, u64 *);
extern void func_L01_005B0B70(u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_005BAE58(u8 *, void *, s32, f32, f32);
extern void func_L01_00569EA0(void *);
extern void func_L01_00494F80(u8 *);
extern void func_L01_00494EF8(u8 *, s32);

extern u64 D_0039D948[];

void func_L01_00494A80(u8 *arg0) {
    u8 *s1 = *(u8 **)(arg0 + 0xAC);
    u8 *p50;
    u8 *p310;
    u8 *p280;
    u8 *p288;
    u8 *p3F0;
    u8 *p438;
    u8 *pos;
    s32 i;

    if (func_00472560(2) != 0) {
        *(u16 *)(arg0 + 0x34) |= 0x8000;
    }

    func_00484098(arg0);
    func_00488870(arg0, 1.0f, 0.5f, 1.0f, 6.0f);
    func_004888E0(arg0, 0.0055555557f, 0.0055555557f, 0.050000004f, 0.10000001f, 0.06666667f, 0.06666667f, 0.18333334f);
    func_00488980(arg0, 0.0034906587f, 0.0034906587f, 0.20943953f);

    p50 = s1 + 0x50;
    *(f32 *)(p50 + 0x10) = 0.5f;
    *(f32 *)(p50 + 0x110) = 0.3f;
    *(f32 *)(p50 + 0x14) = 0.5f;
    *(u32 *)(s1 + 0x50) |= 2;
    func_004844E0(arg0, D_0039D948, NULL);

    func_L01_005B0B70(arg0, 0x14, 7, 1, -1, 0xFFFF, 0xFFFF, -1, -1);

    p310 = s1 + 0x310;
    *(s16 *)(p310 + 0x1C) = 3;
    *(s16 *)(p310 + 0x1A) = 5;
    *(f32 *)(p310 + 0x44) = 2.25f;
    p280 = s1 + 0x280;
    *(s16 *)(p280 + 0x2C) = 8;
    p280[0x30] = 0x14;
    p280[0x32] = 0xE;
    *(f32 *)(p280 + 0x14) = 1.5f;
    p280[0x3C] = 1;
    p280[0x36] = 0;
    if (*(s32 *)(p280 + 4) < 2) {
        *(s32 *)(p280 + 4) = 0x64;
        *(f32 *)(s1 + 0x280) = (f32)*(s32 *)(s1 + 0x284);
    }

    pos = arg0 + 0x10;
    p3F0 = s1 + 0x3F0;
    p438 = s1 + 0x438;
    p288 = s1 + 0x288;
    for (i = 0; i < 3; i++) {
        if (p288[i] < 2) {
            p288[i] = 1;
        }
    }

    func_L01_005BAE58(arg0, pos, 0x8300, 1.0f, 4.0f);
    *(f32 *)(p3F0 + 4) = 1.0f;
    *(u32 *)(p3F0 + 8) |= 4;
    *(u16 *)(arg0 + 0x36) |= 0x10;
    func_L01_00569EA0(p438);

    if (s1[0x458] != 0 && s1[0x459] != 0) {
        func_L01_00494F80(arg0);
    } else {
        func_L01_00494EF8(arg0, 1);
    }
}
