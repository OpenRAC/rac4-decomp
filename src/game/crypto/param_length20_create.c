/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F4DE0 (src/levels/39_multiplayer_menu/L39_004F4C98.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

extern s32 crypto_pool_alloc(void *, void *, s32);
extern s32 entry_list_append(void *, void *, void *);

/* Creates an 8-byte parameter from a number that must be exactly 0x14 (20), otherwise 0x21D is returned.
 * Parameters: key, ctx (pool context), value (pointer). Returns 0 or an error code. */
s32 param_length20_create(void *key, void *ctx, s32 *value) {
    s32 *buf;
    s32 length = *value;
    s32 err;
    if (length != 0x14) {
        return 0x21D;
    }
    err = crypto_pool_alloc(ctx, &buf, 8);
    if (err != 0) {
        return err;
    }
    *buf = length;
    return entry_list_append(ctx, key, buf);
}
