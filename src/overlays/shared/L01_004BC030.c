#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern void func_004771B0(u8 *, s32);
extern void func_L00_0061E6E0(u8 *, s32, s32);
extern void func_L01_0059B5C0(u8 *, u8 *, s32, f32, f32);
extern void func_004851A0(u8 *);

// Outside states 7 and 9: calls func_004771B0, func_L00_0061E6E0(5) when bit 0 of +0x34 is
// clear, copies the position to the object at +0x2C0 of its block, then func_L01_0059B5C0
// on +0x340 and func_004851A0.
void func_L01_004BC030(u8 *arg0) {
    u8 *vars;
    u8 *other;

    if (arg0[0x20] == 9 || arg0[0x20] == 7) {
        return;
    }
    vars = *(u8 **)(arg0 + 0xAC);
    func_004771B0(arg0, 0);
    if ((arg0[0x34] ^ 1) & 1) {
        func_L00_0061E6E0(arg0, 5, -1);
    }
    other = *(u8 **)(vars + 0x2C0);
    if (other != NULL) {
        *(u128 *)(other + 0x10) = *(u128 *)(arg0 + 0x10);
    }
    func_L01_0059B5C0(arg0, vars + 0x2F0, 5, 0.03f, 0.3f);
    func_004851A0(arg0);
}
