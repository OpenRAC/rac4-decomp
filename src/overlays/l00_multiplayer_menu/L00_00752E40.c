#include "common.h"

extern s32 func_L00_005C9F50(s32);
extern s32 func_L00_00719A28(void *, s32, s32, s32, s32, s32, s32, f32);
extern void func_L00_007647B0(s32);
extern void *D_00220D14;
extern s32 D_002213C4;
extern s32 D_002213D4;
extern s32 D_00171D44[];

// Opens the 0x1CAA dialog; on a yes answer copies the selection and sets state 7.
s32 func_L00_00752E40(void) {
    s32 *p;
    func_L00_007647B0(0x6C);
    if (func_L00_00719A28(D_00220D14, 0, func_L00_005C9F50(0x1CAA), 3, 0, 1, 0, 0.6f) == 1) {
        p = D_00171D44;
        p[0] = D_002213C4;
        func_L00_007647B0(0x6D);
        D_002213D4 = 7;
    } else {
        func_L00_007647B0(0x6E);
    }
    return 1;
}
