#include "common.h"

extern s32 func_L00_007755B0(s32 a0, s32 a1);

static inline u32 align_up(u32 v, u32 a) {
    u32 r = v % a;
    if (r != 0) {
        v += a - r;
    }
    return v;
}

// Sums the aligned sizes of a header and two sub-blocks.
s32 func_L00_007756D8(u32 base, s32 first_count, s32 second_count) {
    u32 end;

    end = align_up(base + 0x34, 4);
    end = align_up(end + func_L00_007755B0(end, first_count), 4);
    end = align_up(end + func_L00_007755B0(end, second_count), 4);
    return end - base;
}
