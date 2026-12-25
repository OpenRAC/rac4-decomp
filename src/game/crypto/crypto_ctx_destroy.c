/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/game.h"

void crypto_handle_release_sub(void *);
extern s32 lib_free(void *);
s32 pool_destroy(u8 *);
/* Tears down a cipher context: releases its sub-object, releases and frees its resource, and
   destroys its pool. */
void crypto_ctx_destroy(Request *context) {
    crypto_handle_release_sub(context->state);
    if (context->resource != 0) {
        context->resource->release(context->resource);
        lib_free(context->resource);
    }
    pool_destroy((u8 *)context);
}
