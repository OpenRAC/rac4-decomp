#include "common.h"

extern s32 D_001E0D78[];

/* Turns the sign of D_001E0D78 round. */
void func_L00_0073AAA0(void) {
    D_001E0D78[0] = -D_001E0D78[0];
}
