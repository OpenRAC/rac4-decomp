/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

/* Reduces each of the low seven nibbles of value to three bits and puts a step count in the top
   nibble: the low three bits of the old top nibble, or 5 when those are zero. */
u32 dnas_normalize_code_mp_2(s32 value) {
    u32 out;
    s32 top;
    s32 nib;
    s32 step_count;
    s32 i;

    out = 0;
    top = value >> 28;
    nib = 0xF;
    nib = top & nib;
    if ((top & 7) != 0) {
        step_count = nib - (nib & 8);
    } else {
        step_count = 5;
    }
    for (i = 0; i < 7; i++) {
        out |= ((value >> (i * 4)) & 7) << (i * 4);
    }
    return (out & 0xFFFFFFF) | (step_count << 28);
}
