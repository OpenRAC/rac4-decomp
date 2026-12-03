#include "common.h"

extern s32 func_L00_005A00F8(void);
extern void func_L00_005B0038(void *, void *, s32);
extern void func_L00_005CBF20(s32);
extern void func_L15_004D6FD0(void *arg0, s32 arg1, s32 arg2);
extern void func_L15_004D74D0();
extern void func_L15_004D80A8(void *);
extern void func_L15_004D8168(void *);
extern void func_L15_004D8E90(void *);
extern void func_L15_004D97B8(void *);
extern void func_L15_004DBBD0(void *);
extern void func_L15_004DC2D0(void *);
extern void func_L15_004DEF50(void);
extern void func_L15_004DF920(void);
extern void func_L15_004DFE90(void);
extern void func_L15_004E3BA0(void *arg0, s32 arg1);
extern s32 D_0021DDB4;
extern s32 D_0021DDB8;
extern s32 D_22241C;
s32 D_0022213C = 0;

// Starts the unit's state: either the idle setup or the active setup chosen by arg0's mode byte.
void func_L15_004D7308(u8 *arg0) {
    s32 v;

    func_L15_004D74D0();
    if (D_0022213C != 0 && arg0[0x20] != 3) {
        func_L00_005CBF20(D_0022213C);
        D_0022213C = 0;
    }
    if (func_L00_005A00F8() == 0) {
        v = D_0021DDB4;
        if (v != 2) {
            if (v != 1) {
                if (D_0021DDB8 >= 0x3C) {
                    goto active;
                }
            }
        }
    }
    {
        u8 *o;

        arg0[0x31] = 0;
        *(u16 *)(arg0 + 0x34) |= 1;
        o = *(u8 **)(arg0 + 0xAC);
        *(u16 *)(*(u8 **)(o + 0x104) + 0x34) |= 1;
        (*(u8 **)(o + 0x104))[0x31] = 0;
        func_L15_004D6FD0(arg0, 0, 1);
        func_L15_004D8168(arg0);
        func_L15_004D8E90(arg0);
        return;
    }

active:
    {
        u8 *o;

        arg0[0x31] = 1;
        *(u16 *)(arg0 + 0x34) &= 0xFFFE;
        o = *(u8 **)(arg0 + 0xAC);
        *(u16 *)(*(u8 **)(o + 0x104) + 0x34) &= 0xFFFE;
        (*(u8 **)(o + 0x104))[0x31] = 1;
    }
    switch (arg0[0x69]) {
    case 1:
        func_L15_004D6FD0(arg0, 1, 1);
        func_L15_004E3BA0(arg0, 1);
    case 3:
        func_L15_004D97B8(arg0);
        break;
    case 2:
        func_L15_004DC2D0(arg0);
        break;
    case 4:
        func_L15_004DBBD0(arg0);
        break;
    }
    func_L15_004D80A8(arg0);
    func_L00_005B0038(&D_22241C, (void *)func_L15_004DEF50, (s32)arg0);
    func_L00_005B0038(&D_22241C, (void *)func_L15_004DF920, (s32)arg0);
    func_L00_005B0038(&D_22241C, (void *)func_L15_004DFE90, (s32)arg0);
}
