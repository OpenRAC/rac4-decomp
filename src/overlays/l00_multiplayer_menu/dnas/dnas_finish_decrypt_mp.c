#include "pal/menu_transfer.h"
#include "names/game.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004D1480). */
extern s32 alg_decrypt_finish_checked_mp_menu(s32, s32 *, s32 *, s32, s32, s32);

/* Runs the decryption finishing step on the context, frees it and returns the result. */
s32 dnas_finish_decrypt_mp(Request *a0) {
    s32 buf[4];
    s32 v;
    s32 r;

    do {
        r = alg_decrypt_finish_checked_mp_menu((s32)a0, buf, &v, 0, 0, 0);
    } while (0);
    crypto_handle_free(&a0);
    return r;
}
