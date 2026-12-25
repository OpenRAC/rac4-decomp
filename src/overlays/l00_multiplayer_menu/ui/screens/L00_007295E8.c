#include "common.h"

/* Swaps the two words the arguments point to. */
void func_L00_007295E8(s32 *a, s32 *b) {
    s32 temp_v1;

    temp_v1 = *a;
    *a = *b;
    *b = temp_v1;
}
