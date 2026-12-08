#include "common.h"

typedef struct Type1 {
    char pad[0x30];
    s32 f30;
    s32 f34;
    s64 *f38;
} Type1;

/* Pops one 64-bit value from the stack into the 64-bit slot ((entry & 0xF) + 9) of each list entry flagged 0x80; 4 if the stack is empty. */
s32 func_L00_00554258(Type1 *arg0, s32 *arg1, s32 arg2) {
    s32 i;
    s32 r;

    if (arg0->f30 == 0) {
        return 4;
    }
    for (i = 0; i < arg2; i++) {
        r = arg1[i];
        if (r & 0x80) {
            ((s64 *)arg0)[(r & 0xF) + 9] = arg0->f38[--arg0->f30];
        }
    }
    return 0;
}
