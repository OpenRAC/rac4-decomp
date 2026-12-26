/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F7778 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

/* Copies n bytes from src to dst, front to back, and returns dst. The areas must not overlap. */
void *lib_memcpy(u8 *dst, const u8 *src, u32 n) {
    u8 *start = dst;

    while (n--) {
        *dst++ = *src++;
    }
    return start;
}
