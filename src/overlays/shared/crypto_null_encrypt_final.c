/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004BFB08 (src/levels/39_multiplayer_menu/L39_004BF3A0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

/* Return zero for the negotiating method's empty status hook. */
s32 crypto_null_encrypt_final(void) {
    return 0;
}
