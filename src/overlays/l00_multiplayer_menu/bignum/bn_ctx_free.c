/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
s32 crypto_free(void *);                  /* extern */
s32 bn_clear_free(s32);                     /* extern */

/* Releases the 12 bignums in a temporary pool, then frees the pool if it was heap allocated. */
void bn_ctx_free(void *ctx) {
    s32 bn;
    s32 i;

    i = 0xB;
    bn = ctx + 4;
    do {
        i -= 1;
        bn_clear_free(bn);
        bn += 0x14;
    } while (i >= 0);
    if ((*(s32 *)((u8 *)(ctx) + 0x108)) & 1) {
        crypto_free(ctx);
    }
}
