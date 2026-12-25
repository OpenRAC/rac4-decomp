/* cflags: -mno-split-addresses */
#include "common.h"

/* Counts down an empty loop of six steps and does nothing else. */
void func_L01_00495838(void) {
    s32 i;

    i = 5;
    do {
        i -= 1;
    } while (i >= 0);
}
