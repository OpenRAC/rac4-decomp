#include "common.h"

typedef struct {
    u8 *(*fn0)(u8 *);
    void *unk4;
    void (*fn8)(u8 *, u8 *, u8 *);
    void (*fnC)(u8 *, u8 *, u8 *);
} HandlerTable;

extern s32 func_0045CEC8(s32);
extern HandlerTable *func_0046D428(s32, s32, s32);
extern u8 *func_0047BBD8(u8 *);
extern u8 *func_004765F0(u8 *);
extern u8 *func_00476660(u8 *);
extern void func_L01_0056E858(u8 *, u8 *, u8 *, u8 *);

void func_L01_0056D280(u8 *arg0, s32 arg1, u8 *arg2, u8 *arg3, u8 *arg4) {
    HandlerTable *s4;
    u8 *s0;

    if (arg0 == 0) {
        return;
    }
    s4 = func_0046D428(func_0045CEC8(*(s16 *)(arg0 + 0xBC)), 0xE, 0x1C);
    s0 = s4->fn0(arg0);
    if (s0 != 0) {
        if (arg3 != 0) {
            *(u16 *)(s0 + 0x4E) = *(u16 *)(arg3 + 0x1B8);
        }
        if (s0[0x20] == 0) {
            if (arg2 != 0) {
                s32 i = 0;
                u8 *dst = s0 + 0x44;
                u8 *src = arg2 + 0x1D;
                for (; i < 6; i++) {
                    dst[i] = src[i];
                }
                *(s32 *)(s0 + 0x30) = *(s32 *)(arg2 + 0x10);
                *(s32 *)(s0 + 0x24) = *(s32 *)(arg2 + 0xC);
                *(s32 *)(s0 + 0x34) = *(s32 *)(arg2 + 0x14);
            }
            {
                u8 *v1 = func_0047BBD8(arg0);
                if (v1 != 0) {
                    *(f32 *)(v1 + 0x38) = (arg3 != 0) ? *(f32 *)(arg3 + 0x194) : 10.0f;
                }
            }
            if (arg3 != 0) {
                *(s32 *)(s0 + 0x28) = *(s32 *)(arg3 + 0x18C);
                *(s32 *)(s0 + 0x2C) = *(s32 *)(arg3 + 0x190);
            } else {
                *(s32 *)(s0 + 0x28) = -1;
                *(s32 *)(s0 + 0x2C) = -1;
            }
            {
                u8 *v2 = func_004765F0(arg0);
                if (v2 != 0) {
                    if (arg3 != 0) {
                        *(s32 *)(v2 + 0x48) = *(s32 *)(arg3 + 0x1A4);
                    } else {
                        *(s32 *)(v2 + 0x48) = -1;
                    }
                }
            }
        }
    }
    if (s0 != 0) {
        s0[0x4C] = 1;
    }
    if (s4 != 0 && s4->fn8 != 0) {
        s4->fn8(arg0, arg3, arg2);
    }
    if (arg1 != 0 && s4 != 0 && s4->fnC != 0) {
        s4->fnC(arg0, arg3, arg2);
    }
    if (*(f32 *)(arg4 + 0x400) > 0.0f) {
        u8 *v = func_00476660(arg0);
        if (v != 0) {
            *(f32 *)(v + 0x28) = *(f32 *)(arg4 + 0x400);
        }
    }
    func_L01_0056E858(arg0, arg4, arg3, arg2);
}
