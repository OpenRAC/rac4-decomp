#include "common.h"
#include "pal/menu_transfer.h"
#include "names/pal/game.h"

/* Uses the same request lifetime as the resident wrapper, `dnas_finish_decrypt`. */
extern s32 alg_encrypt_finish_checked(Request *, void *, s32 *, s32, Request *, s32);

s32 dnas_finish_encrypt_resident(Request *request)
{
    s32 status;

    do {
        s32 output[4];
        s32 written;

        status = alg_encrypt_finish_checked(request, output, &written, 0, NULL, 0);
    } while (0);
    crypto_handle_free(&request);
    return status;
}
