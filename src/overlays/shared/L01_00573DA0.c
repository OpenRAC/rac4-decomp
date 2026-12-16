#include "common.h"

typedef struct {
    u8 pad0[0x26];
    s16 unk26;
    s16 unk28;
    u8 unk2A;
    u8 pad2B[0x5];
} Entry48;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u16 unkC;
    s16 unkE;
} Entry16;

extern s32 func_L01_00572020(s32, s32);
extern void func_L01_005722C8(void *);
extern s32 func_L01_00573B60(void *, void *, s32, f32, f32, s32);
extern void func_L01_00573CD0(void);

s32 D_0021E948 = 0;
extern s16 D_0024D120[0x1000];
extern Entry48 D_0024F120[0x800];
extern Entry16 D_0024B0A0[8];
extern u8 D_0024AF20[];
extern u8 D_0024AF40[];
extern u8 D_0024AF60[];
extern u8 D_0024AF80[];
extern u8 D_0024AFA0[];
extern u8 D_0024AFC0[];
extern u8 D_0024AFE0[];
extern s32 D_00222C3C;
extern s32 D_00222C38;
extern s32 D_00222B50;

s32 func_L01_00573DA0(void) {
    s32 i;

    if (D_0021E948 == 0) {
        u16 val = 0x801;
        for (i = 0xFFF; i >= 0; i--) {
            D_0024D120[i] = val;
        }
        D_00222C3C = 0x801;
        D_00222C38 = 0;
        for (i = 0; i < 0x800; i++) {
            if (func_L01_00572020((u16)i, 1) == 0) {
                return 0;
            }
            D_0024F120[i].unk28 = i + 1;
            D_0024F120[i].unk26 = 0x801;
            D_0024F120[i].unk2A |= 0x80;
        }
        D_0024F120[0x7FF].unk28 = 0x801;
        for (i = 0; i < 8; i++) {
            D_0024B0A0[i].unk8 = i;
            D_0024B0A0[i].unk0 = 0;
            D_0024B0A0[i].unk6 = 0;
            D_0024B0A0[i].unkC = 0xFFFF;
        }
        if (func_L01_00573B60(D_0024AF20, &D_00222B50, 0, 0.0f, 1024.0f, 1) != 0 &&
            func_L01_00573B60(D_0024AF40, &D_00222B50, 1, 1.0f, 128.0f, 1) != 0 &&
            func_L01_00573B60(D_0024AF60, &D_00222B50, 3, 0.0f, 1024.0f, 1) != 0 &&
            func_L01_00573B60(D_0024AF80, &D_00222B50, 4, 0.0f, 1024.0f, 1) != 0 &&
            func_L01_00573B60(D_0024AFA0, &D_00222B50, 5, 0.0f, 1024.0f, 0) != 0 &&
            func_L01_00573B60(D_0024AFC0, &D_00222B50, 6, 0.0f, 1024.0f, 0) != 0) {
            func_L01_005722C8(D_0024AFE0);
            func_L01_00573CD0();
            D_0021E948 = 1;
            return 1;
        }
    }
    return 1;
}
