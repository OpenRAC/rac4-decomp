#include "common.h"

extern s32 func_L01_00585D40(u8 *);
extern void func_L02_00538488(u8 *);
extern void func_00473A88(u8 *, s32, s32);
extern void func_004534D0(s32 *);
extern u8 *func_0046D428(s32, s32, s32);
extern s32 func_L01_00585BB0(u8 *);
extern s32 func_0045E038(s32);
extern void func_L02_00587E08(s32, s32, s32);
extern void func_L02_00587E30(s32, s32, s32, s32);

extern u8 *D_00222794;
extern u8 *D_002227AC;

void func_L02_004CF760(u8 *arg0) {
    u8 *s1;

    if (func_L01_00585D40(arg0) != 0) {
        return;
    }

    s1 = *(u8 **)(arg0 + 0xAC);
    if (arg0[0x20] == 0) {
        s32 first;
        u8 flags = arg0[0xBE];
        if ((flags ^ 1) & 1) {
            first = 1;
            arg0[0xBE] = flags | 1;
        } else {
            first = 0;
        }
        if (first != 0) {
            u8 *p;
            arg0[0x30] = 0xFF;
            *(s32 *)(s1 + 0x70) = (s32)((f32)*(s32 *)(s1 + 0x6C) * 60.0f);
            func_L02_00538488(arg0);
            arg0[0x31] = 0;
            *(u16 *)(arg0 + 0x34) |= 1;
            for (p = D_00222794; p < D_002227AC; p += 0x100) {
                if (*(s16 *)(p + 0xBC) == 0x2402) {
                    *(s32 *)(s1 + 0x74) += 1;
                }
            }
        } else {
            func_00473A88(arg0, 1, -1);
        }
    } else if (arg0[0x20] == 1) {
        u8 *s0;
        if (*(s32 *)(s1 + 0x6C) > 0) {
            func_004534D0((s32 *)(s1 + 0x70));
        }
        *(s32 *)(s1 + 0x78) = 0;
        for (s0 = D_00222794; s0 < D_002227AC; s0 += 0x100) {
            if (*(s16 *)(s0 + 0xBC) == 0x2402) {
                u8 *t = func_0046D428(0x2402, 0x14, 8);
                if (t != 0 && *(void **)(t + 4) != 0) {
                    if (((s32 (*)(u8 *))*(void **)(t + 4))(s0) != 0) {
                        *(s32 *)(s1 + 0x78) += 1;
                    }
                }
            }
        }
        if (func_L01_00585BB0(arg0) != 0) {
            func_00473A88(arg0, 2, -1);
        }
    }

    if (*(s32 *)(s1 + 0x6C) > 0) {
        func_L02_00587E08(0, func_0045E038(0x255D), *(s32 *)(s1 + 0x70));
    }
    func_L02_00587E30(0, func_0045E038(0x255C), *(s32 *)(s1 + 0x78), *(s32 *)(s1 + 0x74));
}
