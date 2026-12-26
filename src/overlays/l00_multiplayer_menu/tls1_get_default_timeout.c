/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004C2450 (src/levels/39_multiplayer_menu/L39_004C1F40.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

/* Return the SSLv3 session timeout of two hours. */
s32 tls1_get_default_timeout(void) {
    return 7200;
}
