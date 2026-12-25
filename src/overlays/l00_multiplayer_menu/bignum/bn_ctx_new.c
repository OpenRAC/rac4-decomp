/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
void *crypto_malloc(s32);                   /* extern */
s32 bn_ctx_init(void *);                  /* extern */

/* Allocates and initializes a pool of temporary bignums and marks it as heap-owned; returns null
   on failure. */
void *bn_ctx_new(void) {
    void *ctx;
    void *result;

    ctx = crypto_malloc(0x110);
    result = NULL;
    if (ctx != NULL) {
        bn_ctx_init(ctx);
        (*(s32 *)((u8 *)(ctx) + 0x108)) = 1;
        result = ctx;
    }
    return result;
}
