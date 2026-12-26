/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F7208 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 pool_alloc_copy(void *, s32 *, void *, void *);
extern void des_set_odd_parity(u8 *);
extern s32 alg_register_pair(void *, s32, s32);
extern s32 entry_list_append(void *, void *, s32);
extern s32 des_parity_key_type[];

/* Copies 8 bytes from a1 into a tracked buffer in pool a0, initialises them with `des_set_odd_parity`, checks them with `alg_register_pair` and adds the buffer to the entry list under `des_parity_key_type`.
 * Returns 0 or the first error code. */
s32 des_parity_key_load(void *ctx, void *src) {
    s32 copy;
    s32 err;

    err = ((s32 (*)(void *, s32 *, void *, s32))pool_alloc_copy)(ctx, &copy, src, 8);
    if (err != 0)
        return err;
    des_set_odd_parity((u8 *)copy);
    err = alg_register_pair(ctx, copy, 8);
    if (err != 0)
        return err;
    return entry_list_append(ctx, des_parity_key_type, copy);
}
