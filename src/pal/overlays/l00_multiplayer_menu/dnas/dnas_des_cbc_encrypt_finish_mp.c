/* C adapted from OpenRAC/rac3-decomp func_L39_004D1480. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 alg_encrypt_finish_checked_mp_menu(s32, s32 *, s32 *, s32, s32, s32);
extern void crypto_handle_free(s32 *);

s32 dnas_des_cbc_encrypt_finish_mp(s32 a0) {
    s32 buf[4];
    s32 v;
    s32 r;

    do {
        r = alg_encrypt_finish_checked_mp_menu(a0, buf, &v, 0, 0, 0);
    } while (0);
    crypto_handle_free(&a0);
    return r;
}
