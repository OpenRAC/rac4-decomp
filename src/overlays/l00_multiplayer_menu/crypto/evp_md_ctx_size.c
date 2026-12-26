/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004DE8E8 (src/levels/39_multiplayer_menu/L39_004DE8E8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

/* Return the digest length in bytes from the method installed in ctx. */
s32 evp_md_ctx_size(void *ctx) {
    return (*(s32 *)((u8 *)*(s32 *)ctx + 8));
}
