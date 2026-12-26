/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_00508068 (src/levels/39_multiplayer_menu/L39_00507878.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

extern u8 D_003CBB70[];

/* Stores the address D_003CBB70 in *arg0 and returns 0.
 * Parameter arg0 receives the pointer. */
s32 dnas_get_cipher_method(void **out) {
    *out = D_003CBB70;
    return 0;
}
