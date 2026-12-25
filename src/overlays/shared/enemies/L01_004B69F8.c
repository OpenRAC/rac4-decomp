#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005FC990(void *);
extern s64 func_L01_004B8360(u8 *object);
extern s32 func_L01_00573C00(s32 a, s32 b, s32 c);
extern void joint_layer_update(void *, void *, s32, f32, f32);
extern void func_L01_004B8EC8(void);

// When func_L01_004B8360 says no, runs two sub-object updates, toggles bit 0x100 of the 0x54 word
// around the 0x11 state, and starts func_L01_004B8EC8 when the 0x482 byte is clear.
void func_L01_004B69F8(u8 *arg0) {
    u8 *temp_s0;
    s32 st;

    if (func_L01_004B8360(arg0) == 0) {
        temp_s0 = *(u8 **)(arg0 + 0xAC);
        st = 0x11;
        joint_layer_update(arg0, temp_s0 + 0x490, 1, 0.03f, 0.3f);
        joint_layer_update(arg0, temp_s0 + 0x510, 2, 0.03f, 0.3f);
        if (arg0[0x20] == st) {
            *(s32 *)(temp_s0 + 0x54) = *(s32 *)(temp_s0 + 0x54) & ~0x100;
        }
        func_L00_005FC990(arg0);
        if (arg0[0x20] == st) {
            *(s32 *)(temp_s0 + 0x54) = *(s32 *)(temp_s0 + 0x54) | 0x100;
        }
        if (temp_s0[0x482] == 0) {
            func_L01_00573C00((s32)func_L01_004B8EC8, (s32)arg0, 0);
        }
    }
}
