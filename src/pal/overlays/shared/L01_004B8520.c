#include "common.h"

extern s64 func_L01_004B9EC0(int arg0);
extern void func_L01_0059F8F8(u8 *, u8 *, s32, f32, f32);
extern s32 func_00487920(u8 *);
extern void func_L01_005767F8(void *, u8 *, s32);
extern void func_L01_004BAA40(void);

void func_L01_004B8520(u8 *arg0) {
    u8 *vars;

    if (func_L01_004B9EC0((s32)arg0) == 0) {
        vars = *(u8 **)(arg0 + 0xAC);
        func_L01_0059F8F8(arg0, vars + 0x490, 1, 0.0432f, 0.43200004f);
        func_L01_0059F8F8(arg0, vars + 0x510, 2, 0.0432f, 0.43200004f);
        if (arg0[0x20] == 0x11) {
            *(s32 *)(vars + 0x54) &= ~0x100;
        }
        func_00487920(arg0);
        if (arg0[0x20] == 0x11) {
            *(s32 *)(vars + 0x54) |= 0x100;
        }
        if (vars[0x482] == 0) {
            func_L01_005767F8((void *)func_L01_004BAA40, arg0, 0);
        }
    }
}
