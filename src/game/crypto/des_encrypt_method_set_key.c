/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004F56A0 (src/levels/39_multiplayer_menu/L39_004F5670.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

extern void des_set_key_schedule();

/* Calls `des_set_key_schedule` and returns 0. */
s32 des_encrypt_method_set_key(void) {
    des_set_key_schedule();
    return 0;
}
