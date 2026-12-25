/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern void *libc_memset(void *, s32, u32);

/* Writes 256 zero bytes to the output, sets the length to 0x100 and returns 0, or 0x2711 on
   failure. */
s32 crypto_null_dh_agree(void *state, const void *input, s32 length, void *output, s32 *outLength)
{
    if (libc_memset(output, 0, 256) == NULL) {
        return 0x2711;
    }
    *outLength = 256;
    return 0;
}
