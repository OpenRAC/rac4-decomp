/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_006E0B18 (src/levels/39_multiplayer_menu/L39_006E0B18.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

extern s32 evp_pkey_base_id();

/* Passes the call on to evp_pkey_base_id. The arguments stay in their registers. */
s32 evp_pkey_base_id_forward(void) {
    return evp_pkey_base_id();
}
