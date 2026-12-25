/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_memcpy(u8 *, u8 *, s32);

/* Copies len bytes from src to dst unchanged and sets the output length. Returns 0, or 0x2711 if
   the copy fails. */
s32 crypto_null_encrypt_update(u8 *arg0, u8 *src, s32 len, u8 *dst, s32 *out_len) {
    if (libc_memcpy(dst, src, len) != 0) {
        *out_len = len;
        return 0;
    }
    return 0x2711;
}
