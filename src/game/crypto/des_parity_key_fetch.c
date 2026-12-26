/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F7270 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 alg_fetch_or_make_entry(void *, void *, void *);
extern s32 des_check_key_parity_status(void *);
extern u8 des_key_type[];

/* Looks up the entry stored under `des_key_type` in x (`alg_fetch_or_make_entry`), stores it in *obj and returns `des_check_key_parity_status` of it,
 * or the lookup's error. */
s32 des_parity_key_fetch(void **obj, void *x) {
    s32 err;

    if ((err = alg_fetch_or_make_entry(x, obj, des_key_type)) != 0) {
        return err;
    }
    return des_check_key_parity_status(*obj);
}
