/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern char D_003CCEE0[];

/* Store the address of the key table and return 1. */
s32 func_003FFB10(void **out)
{
    *out = D_003CCEE0;
    return 1;
}
