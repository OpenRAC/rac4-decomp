#include "common.h"

typedef int u128 __attribute__((mode(TI)));
u8 *D_00220B70 = 0;
extern s32 D_00390250[];
extern u8 *D_00222C18;
extern u8 *D_00222DA0;
extern void func_L01_003CD640(s32, u128, u128, s32, s32, s32, s32, s32, s32 *, s32);
extern void func_L01_003CD7F0(s32, u128, u128, s32, s32, s32, s32, s32, s32 *, s32);
// Pick a handler by whether the indexed entry's float is zero; clear *out when the index is out of range.
void func_L01_003CDFA8(s32 a0, u128 a1, u128 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 *out, s32 s8) {
    u8 *rec;
    s32 idx;
    if (D_00220B70 != 0) {
        idx = D_00390250[a0];
        rec = D_00222C18 + (*(s32 *)(*(u8 **)(D_00220B70 + 0xAC) + 0x54) * 0x30 + 0x20);
        if (idx < *(s16 *)(rec + 0x12)) {
            u8 *entry = D_00222DA0;
            entry += (*(s32 **)(rec + 0x20))[idx] * 128;
            if (*(f32 *)(entry + 0x3C) == 0.0f) {
                func_L01_003CD7F0(a0, a1, a2, a3, t0, t1, t2, t3, out, s8);
            } else {
                func_L01_003CD640(a0, a1, a2, a3, t0, t1, t2, t3, out, s8);
            }
        } else {
            *out = 0;
        }
    }
}
