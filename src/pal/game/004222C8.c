/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 D_00221388;
extern u8 D_002211A0;
extern u128 D_00222560[];

extern s32 func_004730F8(void *);
extern void func_00474368(u8 *, s32, s32);
extern s32 func_004519F0(void *, void *, void *, void *, u8, s16, s32);
extern void func_00477680__pal(u128 *, u8 *);
extern void func_00421C28(u8 *, u8 *, f32, f32);
extern s32 timer_tick_short(s16 *);

void func_004222C8(u8 *arg0, u8 *arg1, s16 arg2, s32 arg3, s32 arg4) {
    s32 first;
    f32 a;
    f32 b;

    if (func_004730F8(*(void **)(arg1 + 0x30)) != 0) {
        *(s32 *)(arg1 + 0x30) = 0;
        if (arg0[0x20] != arg3) {
            func_00474368(arg0, arg3, -1);
        }
        return;
    }
    if (arg2 < 0) {
        if (func_004519F0(&D_00221388, *(void **)(arg1 + 0x30), arg0 + 0x10, arg1, arg1[0x3E], *(s16 *)(arg1 + 0x38), 1) == 0) {
            func_00474368(arg0, arg3, -1);
        }
        if (D_002211A0 != 0) {
            func_00477680__pal(D_00222560, arg0 + 0xF0);
        }
        return;
    }
    if ((arg0[0xBE] ^ 1) & 1) {
        arg0[0xBE] |= 1;
        first = 1;
    } else {
        first = 0;
    }
    if (first && *(s16 *)(arg1 + 0x3A) <= 0) {
        *(s16 *)(arg1 + 0x3C) = 0;
        *(s16 *)(arg1 + 0x3A) = (arg2 * 5 + 2) / 6;
    }
    if (func_004519F0(&D_00221388, *(void **)(arg1 + 0x30), arg0 + 0x10, arg1, arg1[0x3E], *(s16 *)(arg1 + 0x38), 1) == 0) {
        func_00474368(arg0, arg3, -1);
        return;
    }
    if (D_002211A0 != 0) {
        func_00477680__pal(D_00222560, arg0 + 0xF0);
    }
    a = 1.0f - (f32)*(s16 *)(arg1 + 0x3A) / (f32)arg2;
    b = *(f32 *)(*(u8 **)(arg1 + 0x30) + 0xC) * 0.00048828125f;
    if (arg4 != 0) {
        func_00421C28(arg0, arg1, a, b);
    }
    if (timer_tick_short((s16 *)(arg1 + 0x3A)) != 0) {
        func_00474368(arg0, arg3, -1);
    }
}
