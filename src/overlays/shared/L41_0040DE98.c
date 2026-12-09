#include "common.h"

extern s32 D_00172378[];
s32 D_002212E8[4] __attribute__((section(".sdata"))) = {0};

/* Tests whether the entry has a timestamp within the last 2000 ticks. */
s32 func_L41_0040DE98(s32 index) {
    s32 *entry = D_002212E8 + index;
    s32 now = D_00172378[0];
    s32 time = *entry;
    s32 elapsed = now - time;

    if (time == 0 || elapsed > 2000) {
        return 0;
    }
    return 1;
}
