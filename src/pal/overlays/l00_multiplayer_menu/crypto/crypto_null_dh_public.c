/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern void *libc_memset(void *, s32, u32);

/* Writes 128 zero bytes to the output, sets the length to 0x80 and returns 0, or 0x2711 on
   failure. */
s32 crypto_null_dh_public(void *state, void *output, s32 *length)
{
    if (libc_memset(output, 0, 128) == NULL) {
        return 0x2711;
    }
    *length = 128;
    return 0;
}
