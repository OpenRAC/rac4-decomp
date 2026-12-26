/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004DC030 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void *libc_memcpy(void *, void *, s32);

/* Copy len bytes from src to dst unchanged and set out_len. Return
 * zero or a buffer error. */
s32 crypto_null_decrypt_update(void *unused, void *src, s32 len, void *dst, s32 *out_len) {
    if (libc_memcpy(dst, src, len) != 0) {
        *out_len = len;
        return 0;
    }
    return 0x2711;
}
