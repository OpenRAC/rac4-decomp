/* cflags: @ee29 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
s32 libc_memset();
s32 ERR_put_error(s32, s32, s32, s32, s32); /* extern */
s32 crypto_malloc(s32);                     /* extern */

/* Allocates and zeroes a 0x60-byte encoding context; reports an error and returns 0 if
   allocation fails. */
s32 evp_encode_ctx_new(void) {
    s32 ctx;

    ctx = crypto_malloc(0x60);
    if (ctx == 0) {
        ERR_put_error(6, 0x72, 0x21, 0, 0);
        return 0;
    }
    libc_memset(ctx, 0, 0x60);
    return ctx;
}
