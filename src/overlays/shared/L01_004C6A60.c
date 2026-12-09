/* cflags: -mno-split-addresses */
#include "common.h"

extern void func_005A85F8(void *, s32, s32);
extern void *func_L00_005EAC30(void *);
extern void func_L00_005EB750(void *, s32);
extern void func_L00_005F15B8(s32 arg0);
extern s32 func_L00_0066D220(s32, s32, void *);
extern s32 func_L01_00593D50(void *, f32, f32, f32);
extern void func_L01_005A1B38(void *p);
extern s32 func_L01_005AE158(void *p);
extern f32 D_223D10[];
extern f32 D_223D14[];
extern f32 D_223D18[];
extern f32 D_223D1C[];
extern f32 D_223D20[];
extern u8 D_223D24;
extern s32 D_223D2C[];
extern s32 D_223D30[];
extern u8 D_00223D28;
s32 D_00221FB0 = 0;
s32 D_00221FAC = 0;

// Per-frame update: runs the two calls, flags +0x593 when the linked pointer matches, then copies the table at D_223D10 into the record at +0x24 and sets the timer at +0x4.
void func_L01_004C6A60(u8 *arg0) {
    u8 *temp_s1;
    u8 *temp_a0;
    u8 *temp_v0;
    u8 *temp_v1;
    u8 *temp_a0_2;
    u8 *temp_v0_2;

    temp_s1 = *(u8 **)(arg0 + 0xAC);
    if (func_L01_005AE158(arg0) == 0 && *(s16 *)(temp_s1 + 0x2A4) == 1) {
        func_L00_0066D220(0xA, 0, arg0);
    }
    func_L00_005EB750(arg0, 0);
    func_005A85F8(arg0, 5, -1);
    func_L01_00593D50(arg0, 32.0f, -1.0f, 0.0f);
    temp_s1[0x593] = 0;
    if ((u32)(arg0[0x20] - 10) < 2) {
        temp_a0 = *(u8 **)(temp_s1 + 0x320);
        if (temp_a0 == *(u8 **)(temp_s1 + 0x574)) {
            temp_v0 = func_L00_005EAC30(temp_a0);
            if (temp_v0 != 0 && *(f32 *)temp_v0 <= 0.0f) {
                temp_s1[0x593] = 1;
            }
        }
    }
    func_L01_005A1B38(arg0);
    func_L00_005F15B8((s32)arg0);
    if (D_00221FB0 != 0) {
        u8 temp_a1 = D_00223D28;
        temp_v1 = *(u8 **)(*(u8 **)(*(u8 **)(arg0 + 0x24) + 0x74) + 0x18);
        temp_a0_2 = *(u8 **)temp_v1;
        temp_a0_2[2] = temp_a1;
        temp_a0_2[1] = D_223D24;
        *(f32 *)(temp_a0_2 + 0x14) = D_223D10[0];
        *(f32 *)(temp_a0_2 + 0x10) = D_223D14[0];
        *(f32 *)(temp_a0_2 + 0x4) = D_223D18[0];
        *(f32 *)(temp_a0_2 + 0x8) = D_223D1C[0];
        *(f32 *)(temp_a0_2 + 0xC) = D_223D20[0];
        *(f32 *)(temp_a0_2 + 0x18) = (f32)D_223D2C[0];
        *(f32 *)(temp_a0_2 + 0x1C) = (f32)D_223D30[0];
    }
    if (D_00221FAC != 0) {
        temp_v0_2 = func_L00_005EAC30(arg0);
        *(s32 *)(temp_v0_2 + 4) = 0x32;
        *(f32 *)temp_v0_2 = 50.0f;
    }
}
