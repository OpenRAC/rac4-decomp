#include "common.h"

extern void func_L00_0059B0F0(s32, s32, s32, f32, f32, f32, f32);
extern void func_L00_006C6AA8(void *, void *, void *, s32, s32, s32, s32, s32);
extern void func_L01_00520C50(s32, s32);

// Clears the pending timer fields of an entity and runs its pending callbacks.
void func_L05_004DF188(u8 *a0) {
    u8 *s0 = *(u8 **)(a0 + 0xAC);
    void *p;

    *(s32 *)(s0 + 0x268) = 0;
    if (*(s16 *)(s0 + 0x270) != 0) {
        *(s16 *)(s0 + 0x270) = 0;
        func_L00_0059B0F0(*(s32 *)(s0 + 0x27C), 0, 0, 1.11002934f, 0.00499999989f, 0.200000003f, *(f32 *)(s0 + 0x268));
    }
    func_L01_00520C50(*(s32 *)(s0 + 0x27C), 0);
    p = *(void **)(s0 + 0x140);
    if (p != NULL) {
        if (*(s32 *)((u8 *)p + 0x25D4) != 0x14) {
            func_L00_006C6AA8(p, (u8 *)p + 0xA0, (u8 *)p + 0xB0, *(s32 *)((u8 *)p + 0x25CC), 0, 1, 0, 1);
        }
        *(void **)(s0 + 0x140) = NULL;
    }
}
