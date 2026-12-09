/* cflags: -mno-split-addresses */
#include "common.h"

extern s32 func_006F5670(s32 arg0);
extern u8 *func_L00_005DD000(s32 arg0, s32 arg1);
extern void func_L00_005E3660(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3);
extern void func_L00_005F4648(void *arg0, s32 arg1);
extern void func_L00_006AD7E0(void *arg0);
extern u8 *D_0021DFF0[];
extern s32 D_0021DFE8[];
extern s32 D_0021E6B4[];
s32 D_002204D0 = 0;

/* Set the default tuning fields, call the object's setup method, and refresh
   the timers when the level flag is set. */
void func_L00_006AC5B8(u8 *arg0) {
    u8 *obj;
    s32 temp_s0;
    u8 *temp_v1;
    u8 *temp_a0;

    *(f32 *)(arg0 + 0x1F0) = 1.05f;
    *(f32 *)(arg0 + 0x1F4) = 0.7f;
    *(f32 *)(arg0 + 0x1F8) = 1.05f;
    *(f32 *)(arg0 + 0x1FC) = 0.7f;
    obj = *(u8 **)(arg0 + 0x14);
    *(f32 *)(arg0 + 0x204) = 0.45f;
    *(f32 *)(arg0 + 0x240) = 0.2025f;
    *(s32 *)(arg0 + 0x24B8) = 0;
    *(s32 *)(arg0 + 0x25CC) = 0;
    *(s32 *)(arg0 + 0x644) = 1;
    ((void (*)(u8 *, s32, s32, s32, s32)) *(void **)(obj + 0x3C))(arg0, 0, 1, 0, 1);
    *(u8 *)(arg0 + 0x266C) = 0;
    *(s32 *)(arg0 + 0x1FE4) = 0x23;
    *(f32 *)(arg0 + 0x104) = 1.0f;
    *(f32 *)(arg0 + 0x108) = 1.0f;
    *(f32 *)(arg0 + 0x25C4) = 1.0f;
    *(f32 *)(arg0 + 0x1FB0) = 0.75f;
    func_L00_006AD7E0(arg0);
    func_L00_005E3660(*(s32 *)(arg0 + 0x2EF0), (s32 *)(arg0 + 0x2E88), (s32 *)(arg0 + 0x2E8C), (s32 *)(arg0 + 0x2E90));
    if (D_0021E6B4[0] == 1) {
        *(s32 *)(arg0 + 0x2F64) = 0;
        *(s32 *)(arg0 + 0x2F60) = 0;
        if (D_0021DFF0[0][0x32] != 0) {
            if (D_002204D0 == 0) {
                D_002204D0 = (s32) func_L00_005DD000(0x2751, 0x80);
            }
            temp_s0 = *(s32 *)(arg0 + 0x2F10);
            func_L00_005F4648(*(void **)(arg0 + 0x2EF0), temp_s0);
            *(s32 *)(*(u8 **)(arg0 + 0x2EF0) + 0x60) = func_006F5670(temp_s0);
            *(u8 *)(D_0021DFE8[0] + *(s32 *)(arg0 + 0x2F10) + 0xFA) = 0;
            *(f32 *)(arg0 + 0x2F24) = 50.0f;
            *(s32 *)(arg0 + 0x2F14) = 0;
            (*(u8 **)(arg0 + 0x2EF0))[0x23] = 0x80;
            temp_v1 = *(u8 **)(arg0 + 0x2EF0);
            *(u16 *)(temp_v1 + 0x34) = (u16) (*(u16 *)(temp_v1 + 0x34) & 0xDFFF);
            temp_a0 = *(u8 **)(arg0 + 0x2EF0);
            *(u16 *)(temp_a0 + 0x36) = (u16) (*(u16 *)(temp_a0 + 0x36) & 0xFFF7);
        }
    }
}
