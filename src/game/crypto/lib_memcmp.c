/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F77B0 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

/* Compares n bytes of a and b and returns the difference of the first bytes that differ (0 when equal). */
s32 lib_memcmp(const void *a, const void *b, u32 n) {
    const u8 *pa = a;
    const u8 *pb = b;

    while (n--) {
        if (*pa != *pb) {
            return *pa - *pb;
        }
        pa++;
        pb++;
    }
    return 0;
}
