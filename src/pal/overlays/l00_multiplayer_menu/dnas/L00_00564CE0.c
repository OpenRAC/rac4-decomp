/* cflags: @ee296 -O2 -G0 */
#include "common.h"

// The same dispatcher as func_L00_005645B8 in L00_005645B8.c, over the pass table that follows its table:
// func_L00_005661C8 turns the code into up to seven 4-bit steps, and each step runs a pass from D_L00_004A9B40.

typedef s32 (*WordPass)(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded);

extern u32 func_L00_005661C8(s32 value);
extern WordPass D_L00_004A9B40[];

s32 func_L00_00564CE0(u32 *start, u32 *end, u32 *base, s32 code, s32 count, s32 *excluded)
{
    s32 steps = func_L00_005661C8(code);
    s32 n = (u32)steps >> 28;
    s32 i;

    for (i = 0; i < n; i++) {
        D_L00_004A9B40[(steps >> (i * 4)) & 0xF](start, end, base, count, excluded);
    }
    return 0;
}
