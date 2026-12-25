/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern char D_003CCED8[];

/* Store the address of the key table and return 1. */
s32 func_003FFA40(void **out)
{
    *out = D_003CCED8;
    return 1;
}
