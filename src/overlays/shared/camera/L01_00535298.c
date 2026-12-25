#include "common.h"

extern s32 D_222980[2];
extern s32 D_23BF10[][16];

/* Append arg1 to the arg0 list when fewer than 16 entries exist and arg1 is not already present. */
void func_L01_00535298(s32 arg0, s32 arg1) {
    s32 count = D_222980[arg0];
    s32 i;
    s32 n;

    if (count < 16) {
        for (i = 0; i < count; i++) {
            if (arg1 == D_23BF10[arg0][i]) {
                return;
            }
        }
        n = D_222980[arg0];
        D_222980[arg0] = n + 1;
        D_23BF10[arg0][n] = arg1;
    }
}
