/* cflags: @ee296 -O2 -G0 */
#include "common.h"

/* US donor: src/overlays/l00_multiplayer_menu/dnas/dnas_string_length.c (685e3d9f). */
s32 func_L00_005334D0(const s8 *text) {
    const s8 *start = text;
    if (*text != 0) {
        do {
            ++text;
        } while (*text != 0);
    }
    return text - start;
}
