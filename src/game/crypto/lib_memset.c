/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F7738 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

/* Fills n bytes at dst with the byte c and returns dst. */
void *lib_memset(void *dst, s32 c, u32 n) {
    u8 *out = dst;

    while (n--) {
        *out++ = c;
    }
    return dst;
}
