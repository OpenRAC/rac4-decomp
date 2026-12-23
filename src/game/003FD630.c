/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004F5010 (src/levels/39_multiplayer_menu/L39_004F4FD8.c, GPL-3.0), the same code in both games. */
#include "common.h"

typedef struct S { u8 pad[0x30]; s32 *tag; struct S *self; } S;

extern s32 func_003FD5F8(S *handle);

/* Returns 0x21B if the handle fails crypto_handle_validate, otherwise 0. A null pointer returns 0. */
s32 func_003FD630(void *handle) {
    s32 err = 0;
    if (handle != 0) {
        err = func_003FD5F8((S *)handle) != 0 ? 0x21B : 0;
    }
    return err;
}
