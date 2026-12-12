#include "common.h"

extern s32 func_01EC94C0(s32 *arg0, s32 arg1);
void *D_0021DFE8 = 0;

// Looks up an object through func_01EC94C0 and, if none is current, makes its f1C the current one and stores arg1 at +0x1C0.
void func_0015F018(s32 arg0, s32 arg1) {
    s32 obj = 0;
    if (func_01EC94C0(&obj, arg1) == 0 && D_0021DFE8 == 0) {
        u8 *p = *(u8 **)(obj + 0x1C);
        D_0021DFE8 = p;
        *(s32 *)(p + 0x1C0) = arg1;
    }
}
