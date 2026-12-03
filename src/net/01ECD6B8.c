/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EA47E8(s32 *table, u32 index);
extern s32 func_01ECC958(void *arg0, s32 arg1);
extern void func_01ECF1A0(void *, s32, s32, s32);
extern u8 *D_00167F38[];

// Picks the slot with the smallest nonzero key, marks it, notifies the handler and then refreshes the other ready slots.
s32 func_01ECD6B8(s32 *arg0, u32 arg1, s32 *arg2) {
    s32 ev[3];
    s32 i;
    u32 best;
    u32 best_key;
    s32 k;
    u8 *t;
    void (*fn)(s32 *);

    best = 0x0FFFFFFF;
    if (arg1 >= 0x100) {
        return 0x17;
    }
    if (arg2 == 0) {
        return 0x17;
    }
    *arg2 = 0x100;
    if (arg0 == 0) {
        return 0x17;
    }
    for (i = 0; i < 0x100; i++) {
        if (arg1 == i) {
            continue;
        }
        t = (u8 *)func_01EA47E8(arg0, i);
        if (t == 0 || *(s32 *)(t + 0xC) != 4) {
            continue;
        }
        best_key = *(u32 *)(t + 0x1C);
        if (best_key != 0 && best_key < best) {
            *arg2 = i;
            best = best_key;
        }
    }
    if (*arg2 != 0x100) {
        t = (u8 *)func_01EA47E8(arg0, *arg2);
        if (t == 0) {
            return 0x17;
        }
        k = *arg2;
        *(s32 *)(t + 0xC) = 5;
        func_01ECC958(arg0, k);
        fn = *(void (**)(s32 *))(D_00167F38[0] + 0x150);
        if (fn != 0) {
            ev[2] = *(s32 *)(D_00167F38[0] + 0x154);
            ev[1] = *arg2;
            ev[0] = (s32)arg0;
            fn(ev);
        }
        i = 0;
        if (*(s32 *)((u8 *)arg0 + 0x460) > 0) {
            do {
                t = (u8 *)func_01EA47E8(arg0, i);
                if (t != 0 && *(s32 *)(t + 0x20) != 0 && *(s32 *)(t + 0xC) == 3 && *arg2 != i) {
                    func_01ECF1A0(arg0, i, *(s32 *)(t + 0x10), *(s32 *)(t + 0x14));
                }
                i++;
            } while (i < *(s32 *)((u8 *)arg0 + 0x460));
        }
    }
    return 0;
}
