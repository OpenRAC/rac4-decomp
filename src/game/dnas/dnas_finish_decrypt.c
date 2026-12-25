#include "pal/menu_transfer.h"
#include "names/game.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004D1480). */
extern s32 alg_decrypt_finish_checked(Request *, s32, s32 *, u32, s32, s32);

/* Finishes a decryption into a local buffer, frees the context and returns the status of the
   finishing call. */
s32 dnas_finish_decrypt(Request *context) {
    s32 tail[4];
    s32 written;
    s32 result;

    do {
        result = alg_decrypt_finish_checked(context, (s32)tail, &written, 0, 0, 0);
    } while (0);
    crypto_handle_free(&context);
    return result;
}
