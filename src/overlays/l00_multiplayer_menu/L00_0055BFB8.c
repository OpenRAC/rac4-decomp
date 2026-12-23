/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_L00_0055BDD0(void *, void *, s32, s32);

/* Pass output and data on with a size of 16 and the given length. Return the result. */
s32 func_L00_0055BFB8(void *output, void *data, s32 length) {
    return func_L00_0055BDD0(output, data, 16, length);
}
