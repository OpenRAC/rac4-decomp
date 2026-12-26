/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F70C8 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 alg_fetch_or_make_entry(void *, void *, void *);
extern u8 alg_buffer_entry_type[];

/* Looks up the entry stored under `alg_buffer_entry_type` (`alg_fetch_or_make_entry`), requires its length to be 0x18 (else 0x21E) and stores its first word in *a0.
 * Parameters: a0 receives the value, a1 is the object. Returns 0 or an error code. */
s32 des3_key_fetch(s32 *out, void *obj)
{
    s32 *entry;
    s32 err;

    err = alg_fetch_or_make_entry(obj, &entry, alg_buffer_entry_type);
    if (err != 0) {
        return err;
    }
    if (entry[1] != 0x18) {
        return 0x21E;
    }
    *out = entry[0];
    return 0;
}
