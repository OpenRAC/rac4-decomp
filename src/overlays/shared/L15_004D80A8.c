#include "common.h"

extern void func_L00_005B0038(void *, void *, s32);
extern s32 func_L00_005BC980(void *p);
extern void func_L01_00594B18(void *, s32, s32);
extern void func_L15_004D8168(void *);
extern void func_L15_004D8E90(void *);
extern void func_L15_004DC118();
extern void func_L15_004DC498(u8 *);
extern s32 func_L15_004E3140(u8 *);
extern s32 func_L15_004E32B8(u8 *);
extern s32 func_L15_004E3428(u8 *);

extern s32 D_222418;

s32 D_0022212C = 0;

// Set up the object's state: reset the timer, cache three lookups, start the sound and the callback.
void func_L15_004D80A8(u8 *arg0) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);

    func_L00_005BC980(vars + 0x1D0);
    func_L15_004DC498(arg0);
    *(s32 *)(vars + 0x394) = func_L15_004E3140(arg0);
    *(s32 *)(vars + 0x3A4) = func_L15_004E32B8(arg0);
    *(s32 *)(vars + 0x3F0) = func_L15_004E3428(arg0);
    if (arg0[0x20] != 0) {
        func_L01_00594B18(&D_0022212C, 0x34BC0, 1);
    }
    if (*(f32 *)(vars + 0x260) > 0.0f) {
        func_L00_005B0038(&D_222418, func_L15_004DC118, (s32)arg0);
    }
    func_L15_004D8168(arg0);
    func_L15_004D8E90(arg0);
}
