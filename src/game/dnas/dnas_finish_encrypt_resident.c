/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 alg_encrypt_finish_checked(s32, s32 *, s32 *, s32, s32, s32);
extern void crypto_handle_free(s32 *);

/* Finalize and release the encryption context. Return the finalization
 * status. */
s32 dnas_finish_encrypt_resident(s32 context) {
    s32 tail[4];
    s32 length;
    s32 status;

    /* do-while(0), as in the other steps of this file's group: without it the compiler gives 72
     * bytes, not retail's 76. */
    do {
        status = alg_encrypt_finish_checked(context, tail, &length, 0, 0, 0);
    } while (0);
    crypto_handle_free(&context);
    return status;
}
