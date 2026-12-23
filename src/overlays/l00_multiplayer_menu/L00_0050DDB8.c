/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_L00_0050D7A0(s32, s32, s32, s32, s32 *);
extern s32 func_L00_0050D998(s32, s32, s32, s32);
extern s32 func_L00_0050DA00(s32);

/* Encrypt blocks from input to output with three key parts and iv.
 * Return zero or -1. */
s32 func_L00_0050DDB8(s32 input, s32 first, s32 second, s32 third, s32 output, s32 iv, s32 blocks)
{
    s32 context;

    if (func_L00_0050D7A0(first, second, third, iv, &context) != 0 || func_L00_0050D998(context, input, output, blocks) != 0) {
        return -1;
    }
    return func_L00_0050DA00(context) ? -1 : 0;
}
