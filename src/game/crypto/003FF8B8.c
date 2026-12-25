/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F7068 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

extern s32 pool_alloc_copy(void *, s32 *, void *, s32);
extern s32 alg_register_pair(void *, s32, s32);
extern s32 entry_list_append(void *, void *, s32);
extern u8 D_003CCEC8[];

/* Copies 0x18 bytes from a1 into a tracked buffer in pool a0, checks them with `alg_register_pair` and adds the buffer to the entry list under the key D_003CCEC8.
 * Returns 0 or the first error code. */
s32 func_003FF8B8(void *ctx, void *src)
{
    s32 copy;
    s32 err;

    err = pool_alloc_copy(ctx, &copy, src, 0x18);
    if (err == 0) {
        err = alg_register_pair(ctx, copy, 0x18);
        if (err == 0) {
            err = entry_list_append(ctx, D_003CCEC8, copy);
        }
    }
    return err;
}
