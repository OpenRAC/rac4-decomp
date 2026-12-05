#include "common.h"

extern s32 func_L00_0071B550();
extern void func_L00_0071BA48(void *, u32);
extern void func_L00_00750918(void *arg0, s32 arg1, u8 arg2);
extern void func_L00_00757098(void *arg0);
extern s32 func_L00_007647B0(s32 identifier);
extern void func_L00_00764958(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3);
extern void *D_00220D14;
extern s32 D_1E0C70[];

typedef s32 (*VFn0)(s32);
typedef s32 (*VFn1)(s32, s32);
typedef void (*VFn2)(s32, s32, s32);

/* Menu event: refreshes the entry, then dispatches the selection in arg1. */
s32 func_L00_00756DB8(void *arg0, s32 arg1) {
    s32 o = (s32)arg0;
    s32 temp_s1;
    s32 temp_s0;
    s32 temp_a2;
    s32 temp_t2;
    s32 temp_t0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_r;
    s32 var_a0;
    s32 var_a1;
    s32 var_a2;
    s32 *var_a3;
    void *temp_a0;

    temp_s1 = (*(VFn0 *)(*(s32 *)(*(s32 *)(o + 0xC0) + 0x58) + 0x90))(*(s32 *)(o + 0xC0));
    temp_s0 = (*(VFn0 *)(*(s32 *)(*(s32 *)(o + 0xC0) + 0x58) + 0x8C))(*(s32 *)(o + 0xC0));
    temp_a2 = (*(VFn0 *)(*(s32 *)(*(s32 *)(o + 0xC0) + 0x58) + 0x94))(*(s32 *)(o + 0xC0));
    temp_t2 = *(s32 *)(o + 0x240);
    func_L00_00764958(temp_s1, temp_s0, temp_a2, temp_t2 | 0x23, temp_t2 | 0x24, temp_t2 | 0x22, temp_t2 | 0x21, temp_t2 | 0x1F);
    if ((*(VFn0 *)(*(s32 *)(*(s32 *)(o + 0xC0) + 0x58) + 0x94))(*(s32 *)(o + 0xC0)) > 0) {
        (*(VFn2 *)(*(s32 *)(*(s32 *)(o + 0xC0) + 0x58) + 0x24))(*(s32 *)(o + 0xC0), 4, 0);
        temp_v1 = *(s32 *)(o + 0x230);
        if (temp_v1 != -1) {
            temp_a0 = *(void **)((u8 *)arg0 + (temp_v1 << 2) + 0xB0);
            func_L00_0071BA48(arg0, (*(u32 (**)(void *))((u8 *)*(void **)((u8 *)temp_a0 + 0x58) + 0x44))(temp_a0));
        } else {
            func_L00_0071BA48(arg0, 0xFFFFFFFF);
        }
        func_L00_00757098(arg0);
    } else {
        (*(VFn2 *)(*(s32 *)(*(s32 *)(o + 0xC0) + 0x58) + 0x24))(*(s32 *)(o + 0xC0), 3, 0);
    }
    if (func_L00_0071B550(arg0, arg1) == 1) {
        return 1;
    }
    if (arg1 == 7) {
        temp_v1 = *(s32 *)(o + 0x230);
        switch (temp_v1) {
        case 4:
            temp_t0 = (*(VFn0 *)(*(s32 *)(*(s32 *)(o + 0xC0) + 0x58) + 0xA8))(*(s32 *)(o + 0xC0));
            var_a1 = -1;
            var_a2 = 0;
            var_a3 = D_1E0C70;
            var_a0 = 0xC;
            do {
                temp_v1_2 = *var_a3;
                if (temp_v1_2 >= 0) {
                    var_a1 = ((var_a2 ^ temp_t0) == 0) ? temp_v1_2 : var_a1;
                    var_a2 += 1;
                }
                var_a0 -= 1;
                var_a3 += 6;
            } while (var_a0 != 0);
            if (var_a1 != -1) {
                func_L00_00750918(*(void **)((u8 *)D_00220D14 + 0xD8), var_a1, 1);
                func_L00_007647B0(0x49);
                *(s32 *)((u8 *)D_00220D14 + 0x118) = 0x1D;
            }
            return 1;
        case 5:
            func_L00_007647B0(0x46);
            *(s32 *)((u8 *)D_00220D14 + 0x11C) = 3;
            return 1;
        case 6:
            func_L00_007647B0(0x47);
            *(s32 *)((u8 *)D_00220D14 + 0x11C) = 0x13;
            return 1;
        }
    }
    temp_r = func_L00_0071B550(arg0, arg1);
    temp_v1 = *(s32 *)(o + 0x230);
    if (temp_v1 != -1) {
        temp_a0 = *(void **)((u8 *)arg0 + (temp_v1 << 2) + 0xB0);
        func_L00_0071BA48(arg0, (*(u32 (**)(void *))((u8 *)*(void **)((u8 *)temp_a0 + 0x58) + 0x44))(temp_a0));
    } else {
        func_L00_0071BA48(arg0, 0xFFFFFFFF);
    }
    return temp_r;
}
