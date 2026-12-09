#include "common.h"

extern s64 func_L05_004DB948(u8 *object);
extern void func_L01_0059B5C0(void *, void *, s32, f32, f32);
extern s32 func_L00_005FC990(void *);
extern s32 func_L01_00593D50(void *, f32, f32, f32);
extern void func_L00_005EEA48(void *, s32, s32, s32);
extern s32 D_002221D4;

/* Advances the 0x6A counter and runs the update calls unless func_L05_004DB948 reports a result or the 0x20 state is 0xFD or 0xFE. */
void func_L05_004DB588(u8 *arg0) {
    u8 *s1;
    u16 t;
    u8 v1;

    s1 = *(u8 **)(arg0 + 0xAC);
    if (func_L05_004DB948(arg0) != 0) return;
    if (arg0 == 0) return;
    v1 = *(u8 *)(arg0 + 0x20);
    if (v1 == 0xFE) return;
    if (v1 == 0xFD) return;
    t = *(u16 *)(arg0 + 0x6A);
    if ((u32)t <= 0xFFFEU) *(u16 *)(arg0 + 0x6A) = (u16)(t + 1);
    func_L01_0059B5C0(arg0, s1 + 0x4B0, 0, 0.0299999993f, 0.300000012f);
    func_L00_005FC990(arg0);
    func_L01_00593D50(arg0, 40.0f, -1.0f, 0.0f);
    if (*(s32 *)(s1 + 0x530) != 0) func_L00_005EEA48(arg0, *(s32 *)(s1 + 0x530), 1, D_002221D4);
}
