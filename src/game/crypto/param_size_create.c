/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F4C98 (src/levels/39_multiplayer_menu/L39_004F4C98.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

extern s32 crypto_pool_alloc(void *, void *, s32);
extern s32 entry_list_append(void *, void *, void *);

/* Creates a 4-byte parameter holding a size. The value must be at most 0x400, otherwise 0x201 is returned.
 * Parameters: key, ctx (pool context), size (pointer to the value). Returns 0 or an error code. */
s32 param_size_create(void *key, void *ctx, u32 *size) {
    u32 *value;
    s32 err;

    if (*size > 0x400) {
        return 0x201;
    }
    err = crypto_pool_alloc(ctx, &value, 4);
    if (err != 0) {
        return err;
    }
    *value = *size;
    return entry_list_append(ctx, key, value);
}
