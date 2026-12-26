/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F4B68 (src/levels/39_multiplayer_menu/L39_004F48B8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

extern s32 crypto_pool_alloc(void *, void *, s32);
extern void mem_copy_checked(void *, void *, s32);
extern s32 entry_list_append(void *, void *, void *);

/* Creates a 4-byte parameter: copies four bytes from src into a new pool buffer and registers it in the context under key.
 * Parameters: key, ctx (pool context), src. Returns 0 or an error code from the allocator or the entry list. */
s32 param_u32_create(void *key, void *ctx, void *src) {
    void *buf;
    s32 err = crypto_pool_alloc(ctx, &buf, 4);
    if (err == 0) {
        mem_copy_checked(buf, src, 4);
        err = entry_list_append(ctx, key, buf);
    }
    return err;
}
