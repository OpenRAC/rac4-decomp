#include "pal/menu_transfer.h"
#include "names/pal/levels.h"

/* Uses the same request lifetime as the resident wrapper, func_003F7118. */
extern void crypto_handle_free_pal(Request **);
extern s32 alg_encrypt_finish_checked_mp_menu(Request *, void *, s32 *, s32, Request *, s32);

s32 func_L00_0055C550(Request *request)
{
    s32 status;

    do {
        s32 output[4];
        s32 written;

        status = alg_encrypt_finish_checked_mp_menu(request, output, &written, 0, NULL, 0);
    } while (0);
    crypto_handle_free_pal(&request);
    return status;
}
