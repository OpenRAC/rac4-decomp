/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004F5010 (src/levels/39_multiplayer_menu/L39_004F4FD8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

typedef struct CryptoHandle { u8 pad[0x30]; s32 *tag; struct CryptoHandle *self; } CryptoHandle;

extern s32 crypto_handle_validate(CryptoHandle *handle);

/* Returns 0x21B if the handle fails crypto_handle_validate, otherwise 0. A null pointer returns 0. */
s32 crypto_handle_check(void *handle) {
    s32 err = 0;
    if (handle != 0) {
        err = crypto_handle_validate((CryptoHandle *)handle) != 0 ? 0x21B : 0;
    }
    return err;
}
