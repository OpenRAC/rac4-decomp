/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F77F0 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

/* Copies n bytes from src to dst, safely when the areas overlap (copies backwards when dst lies inside the source), and returns dst. */
void *lib_memmove(void *dst, const void *src, u32 n)
{
    u8 *out = dst;
    const u8 *in = src;

    if (in < out && out < in + n) {
        in += n;
        out += n;
        while (n--) {
            *--out = *--in;
        }
    } else {
        while (n--) {
            *out++ = *in++;
        }
    }
    return dst;
}
