#include "common.h"

/* Resets the menu's request state, sends the words at D_002215E0 to the entry handler, then sets up the menu entries and clears the flags. */
typedef void (*VFn)(void *, s32, s32);
typedef void (*VFn1)(void *, s32);

extern void func_0069D318(void *, void *);
extern s32 func_L00_0069D028(s32, s32);
extern s32 func_L00_0071B3C8();
extern void func_L00_0071BE28(s32 arg0, s32 arg1, u32 arg2);
extern void func_L00_0071BEB8(void *, s32, s32, s32, u32);
extern void *D_00220D14;
extern u8 D_002215E0[];
extern u8 D_172160[];
extern s8 D_0021F465;
extern s32 D_0021DDAC;
s8 D_002215D1 = 0;

void func_L00_007540A0(u8 *arg0) {
    s32 buf[2];
    s32 *var_s0;
    s32 *var_s1;
    s32 var_s3;
    s32 temp_v0;
    s32 temp_a1;
    u8 *st;
    u8 *temp_a0;

    st = D_172160;
    *(s32 *)(st + 0x258) = 0;
    var_s3 = 0;
    *(s32 *)(st + 0x25C) = 0;
    D_0021DDAC = 1;
    *(s32 *)((u8 *)D_00220D14 + 0x60) = 1;
    *(s32 *)(st + 0x14) = 1;
    func_L00_0071BE28((s32)arg0, 0x15, 0xFFFFFFFF);
    __builtin_memcpy(buf, D_002215E0, 8);
    var_s1 = &buf[1];
    var_s0 = buf;
    do {
        temp_v0 = *var_s0;
        var_s3 += 1;
        var_s0 += 2;
        temp_a1 = *var_s1;
        func_0069D318((void *)(*(s32 *)(arg0 + 0x240) | temp_v0), (void *)temp_a1);
        var_s1 += 2;
    } while (var_s3 == 0);

    temp_a0 = *(u8 **)(arg0 + 0xB0);
    (*(VFn *)(*(u8 **)(temp_a0 + 0x58) + 0x20))(temp_a0, 2, 0);
    temp_a0 = *(u8 **)(arg0 + 0xB8);
    (*(VFn *)(*(u8 **)(temp_a0 + 0x58) + 0x20))(temp_a0, 2, 0);
    temp_a0 = *(u8 **)(arg0 + 0xBC);
    (*(VFn *)(*(u8 **)(temp_a0 + 0x58) + 0x20))(temp_a0, 2, 0);
    temp_a0 = *(u8 **)(arg0 + 0xC0);
    (*(VFn *)(*(u8 **)(temp_a0 + 0x58) + 0x20))(temp_a0, 2, 0);
    temp_a0 = *(u8 **)(arg0 + 0xC4);
    (*(VFn *)(*(u8 **)(temp_a0 + 0x58) + 0x20))(temp_a0, 2, 0);
    temp_a0 = *(u8 **)(arg0 + 0xC8);
    (*(VFn *)(*(u8 **)(temp_a0 + 0x58) + 0x20))(temp_a0, 2, 0);
    temp_a0 = *(u8 **)(arg0 + 0xCC);
    (*(VFn *)(*(u8 **)(temp_a0 + 0x58) + 0x20))(temp_a0, 2, 0);
    temp_a0 = *(u8 **)(arg0 + 0xD0);
    (*(VFn1 *)(*(u8 **)(temp_a0 + 0x58) + 0x54))(temp_a0, 0);
    temp_a0 = *(u8 **)(arg0 + 0xD0);
    (*(VFn *)(*(u8 **)(temp_a0 + 0x58) + 0x20))(temp_a0, (*(u8 *)(arg0 + 0x2E0) != 0) ? 2 : 1, 0);
    temp_a0 = *(u8 **)(arg0 + 0xD4);
    (*(VFn1 *)(*(u8 **)(temp_a0 + 0x58) + 0x54))(temp_a0, 0);
    temp_a0 = *(u8 **)(arg0 + 0xD8);
    (*(VFn1 *)(*(u8 **)(temp_a0 + 0x58) + 0x54))(temp_a0, 0);
    temp_a0 = *(u8 **)(arg0 + 0xDC);
    (*(VFn1 *)(*(u8 **)(temp_a0 + 0x58) + 0x54))(temp_a0, 0);

    func_L00_0071BEB8(arg0, 0x45, 1, 0x13, 0x14);
    func_L00_0069D028(*(s32 *)(arg0 + 0x240) | 0x12, 1);
    func_L00_0071B3C8(arg0);
    D_0021F465 = 0;
    *(u8 *)(arg0 + 0x2E8) = 0;
    D_002215D1 = 0;
}
