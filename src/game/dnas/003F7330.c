/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_003F6F00(s32, s32, s32, s32, s32 *);
extern s32 func_003F70F8(s32, s32, s32, s32);
extern s32 func_003F7160(s32);

/* Encrypt blocks from input to output with three key parts and iv.
 * Return zero or -1. */
s32 func_003F7330(s32 input, s32 first, s32 second, s32 third, s32 output, s32 iv, s32 blocks)
{
    s32 context;

    if (func_003F6F00(first, second, third, iv, &context) != 0 || func_003F70F8(context, input, output, blocks) != 0) {
        return -1;
    }
    return func_003F7160(context) ? -1 : 0;
}
