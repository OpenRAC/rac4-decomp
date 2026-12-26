/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F4BE8 (src/levels/39_multiplayer_menu/L39_004F48B8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

extern s32 crypto_pool_alloc(void *, void *, s32);
extern s32 pool_alloc_copy(void *, s32 *, s32, s32);
extern s32 entry_list_append(void *, void *, void *);

/* Creates a byte-string parameter: src is a pointer and length pair. The bytes are copied into a pool buffer and the length is stored in the second word of the new 8-byte record, which is registered under key.
 * Parameters: key, ctx (pool context), src (pointer, length). Returns 0 or an error code. */
s32 param_bytes_create(void *key, void *ctx, s32 *src) {
    s32 *buf;
    s32 err = crypto_pool_alloc(ctx, &buf, 8);
    if (err != 0) {
        return err;
    }
    err = pool_alloc_copy(ctx, buf, src[0], src[1]);
    if (err != 0) {
        return err;
    }
    buf[1] = src[1];
    return entry_list_append(ctx, key, buf);
}
