#include "common.h"

extern u8 func_001633D0(void);
extern s32 func_L01_004E7F28(const u8 *object, const u8 *owner);
extern void func_L01_004E97E0(void *arg0, void *arg1);
extern void func_L01_004EFDB0(u8 *arg0);
extern void func_L01_004F0DE8(void *arg0);
extern s32 func_L01_006B1D68(s32 a0, void *a1, s32 a2, void *a3);
extern u8 D_003AB940[];

// Per-tick update of an object and its linked child state.
void func_L01_004ECC98(u8 *arg0) {
    u8 *state;
    s32 s2;
    s32 v;

    state = *(u8 **)(arg0 + 0xAC);
    s2 = *(s32 *)(state + 0x2E0);
    if (func_L01_004E7F28(arg0, state)) {
        func_L01_004F0DE8(*(void **)(state + 0x2F4));
    }
    if (arg0[0x67] == 9) {
        if (*(u8 **)(state + 0x2F4) != 0) {
            v = func_001633D0();
            if (v == v / 4 * 4) {
                func_L01_004EFDB0(*(u8 **)(state + 0x2F4));
            } else {
                func_L01_006B1D68(s2, arg0, 9, D_003AB940);
            }
        } else {
            func_L01_006B1D68(s2, arg0, 9, D_003AB940);
        }
    }
    func_L01_004E97E0(arg0, state);
}
