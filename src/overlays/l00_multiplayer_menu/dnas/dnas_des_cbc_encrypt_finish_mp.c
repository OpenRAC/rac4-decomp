/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004D1480 (src/levels/39_multiplayer_menu/L39_004D1480.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 alg_encrypt_finish_checked_mp_menu(s32, s32 *, s32 *, s32, s32, s32);
extern void crypto_handle_free(s32 *);

/* Finalize and release the encryption context. Return the finalization
 * status. */
s32 dnas_des_cbc_encrypt_finish_mp(s32 context) {
    s32 tail[4];
    s32 length;
    s32 status;

    do {
        status = alg_encrypt_finish_checked_mp_menu(context, tail, &length, 0, 0, 0);
    } while (0);
    crypto_handle_free(&context);
    return status;
}
