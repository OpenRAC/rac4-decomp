/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_memset(void *, s32, s32);

/* Writes 256 zero bytes to the output, sets the length to 0x100 and returns 0, or 0x2711 on
   failure. */
s32 crypto_null_dh_agree(void *arg0, void *arg1, void *arg2, void *out, s32 *out_len) {
    if (libc_memset(out, 0, 0x100) == 0) {
        return 0x2711;
    }
    *out_len = 0x100;
    return 0;
}
