/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * SIZE 268/276. A quadword spill and scalar load replace the register extraction. The stack frame also differs.
 * Reproduce: python3 tools/check_func.py --version pal func_L15_004A15B8 nonmatching/pal/l15_control_level/func_L15_004A15B8.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));
typedef union { u128 q; f32 f[4]; } Vec;

extern void func_0046C6B0(u8 *);
extern f32 func_00454208(f32, f32);
extern void func_00474368(u8 *, s32, s32);
extern s32 D_00222794;
extern u8 *D_002942C0[];

/* If both handles are live, seed one flag, measure the two positions, and enter state 1. */
void func_L15_004A15B8(u8 *obj) {
    u8 *state;
    s32 slot;
    s32 which;
    u8 *here;
    u8 *there;
    Vec a;
    Vec b;
    s32 i;

    state = *(u8 **)(obj + 0xAC);
    slot = *(s32 *)(state + 0x194);
    which = *(s32 *)(state + 0x190);
    if (slot == -1 || which == -1) {
        func_0046C6B0(obj);
        return;
    }
    if (*(s32 *)(state + 0x54) < 2) {
        *(s32 *)(state + 0x54) = 20;
        *(f32 *)(state + 0x50) = (f32)*(s32 *)(state + 0x54);
    }
    for (i = 0; i < 1; i++) {
        if (state[0x58 + i] == 0)
            state[0x58 + i] = 1;
    }
    there = D_002942C0[which];
    here = (u8 *)((u32)D_00222794 + (slot << 8));
    a.q = *(u128 *)(here + 0x10);
    b.q = *(u128 *)(there + 0x10);
    *(f32 *)(state + 0x198) = func_00454208(b.f[0] - a.f[0], b.f[1] - a.f[1]);
    *(u32 *)(state + 0x1A8) = 0xFFFFFFFF;
    func_00474368(obj, 1, -1);
}
