/* cflags: -mno-split-addresses */
#include "common.h"

extern s32 D_00222FC0[];

/* Clears the first word of D_00222FC0. */
void func_L00_00682748(void) {
    D_00222FC0[0] = 0;
}
