/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CF720 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

/* Return the byte count before the terminator of text. */
s32 lib_strlen_bytes(s8 *text) {
    s8 *start = text;

    while (*text != 0) {
        text++;
    }
    return text - start;
}
