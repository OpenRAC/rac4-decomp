/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_006E0B18 (src/levels/39_multiplayer_menu/L39_006E0B18.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

extern s32 inet_aton_mp();

/* Passes the call on to inet_aton_mp. The arguments stay in their registers. */
s32 inet_aton_forward(void) {
    return inet_aton_mp();
}
