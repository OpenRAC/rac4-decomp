/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D1B30 (src/levels/39_multiplayer_menu/L39_004D1B30.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

extern s32 alg_encrypt_update_checked_mp_menu(void *, void *, s32 *, s32, void *, s32, s32, s32);

/* Encrypt blocks of eight bytes from input to output in context. Return zero or an error on
   failure or short output. */
s32 dnas_des_cbc_encrypt_update_mp(void *context, void *input, void *output, s32 blocks) {
    s32 length;
    s32 status;

    while ((status = alg_encrypt_update_checked_mp_menu(context, output, &length, blocks * 8, input, blocks * 8, 0, 0)) == 0) {
        if (length != blocks * 8)
            status = -2;
        break;
    }
    return status;
}
