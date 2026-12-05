#include "common.h"

extern s32 D_00223568;
extern u8 D_223558;
extern s32 func_L00_00670610(s16 a0);

// Copies up to 16 results of func_L00_00670610 into D_223558, skipping 0xFF.
void func_L05_00600EF0(s16 *arg0, s32 arg1) {
    s32 cnt;
    s32 n;
    u8 v;
    s16 *p;
    u8 *out;

    p = arg0;
    out = &D_223558;
    if (arg1 > 0x10) arg1 = 0x10;
    cnt = arg1;
    D_00223568 = cnt;
    if (cnt > 0) {
        n = cnt;
        do {
            v = func_L00_00670610(*p++);
            if (v != 0xFF) {
                *out++ = v;
            }
            n--;
        } while (n != 0);
    }
}
