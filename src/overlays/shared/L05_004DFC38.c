/* cflags: -mno-split-addresses */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));
extern void *func_L00_005BD3C0(s16);
extern void func_L00_0066AA58(void *, void *, s32);
extern void func_L00_0066CD78(s32);
extern void func_L01_00490398(u8 *a0);
extern void func_L01_00599C28(void *, u128, void *, void *);
extern u128 D_222950[];

// Copies the 16-byte block at +0xF0, updates the float fields and calls the update helpers.
void func_L05_004DFC38(u8 *a0) {
    u128 tmp;
    u8 *s0;
    void *v;
    f32 f;

    s0 = *(u8 **)(a0 + 0xAC);
    tmp = *(u128 *)(a0 + 0xF0);
    *(f32 *)(a0 + 0xF8) = *(f32 *)(s0 + 0x2C0);
    f = *(f32 *)(s0 + 0x2E0);
    *(f32 *)(s0 + 0x260) = f;
    *(f32 *)(s0 + 0x1B8) = f;
    *(f32 *)(s0 + 0x238) = f;
    if (a0[0x20] != 3) {
        func_L01_00490398(a0);
        if (a0[0x20] != 3) {
            goto cmp;
        }
    }
block_4:
    func_L00_0066AA58(s0 + 0x274, a0, 3);
    goto tail;
cmp:
    if (__builtin_fabsf(*(f32 *)(a0 + 0xF8) - *(f32 *)((u8 *)&tmp + 8)) > 0.001f) {
        func_L00_0066AA58(s0 + 0x274, a0, 4);
        goto tail;
    }
    v = func_L00_005BD3C0(*(s16 *)(s0 + 0x274));
    if (v != NULL && a0 == *(void **)((u8 *)v + 0x1C) && *(u8 *)((u8 *)v + 0x10) != 0) {
        func_L00_0066CD78(*(s32 *)(s0 + 0x274));
        *(s32 *)(s0 + 0x274) = -1;
    }
tail:
    func_L01_00599C28(s0 + 0x50, D_222950[0], &tmp, a0 + 0xF0);
}
