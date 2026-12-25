/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x14];
    s32 f14;
    char _p18[0x44];
    s32 f5C;
    char _p60[0xCC];
    s32 f12C;
};

s32 func_0069D6C0(s32, s32);

/* Stores the mode at +0x12C, sets font 2 on the label and value elements and returns 1. */
s32 func_L00_007150F0(Type1 *row, s32 mode) {
    s32 temp_a0;
    s32 temp_a0_2;

    row->f12C = mode;
    temp_a0 = row->f14;
    if (temp_a0 != 0) {
        func_0069D6C0(temp_a0, 2);
    }
    temp_a0_2 = row->f5C;
    if (temp_a0_2 != 0) {
        func_0069D6C0(temp_a0_2, 2);
    }
    return 1;
}
