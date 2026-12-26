/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* US donor: src/overlays/l00_multiplayer_menu/dnas/dnas_string_length.c (685e3d9f). */
s32 dnas_string_length_mp_menu(const s8 *text) {
    const s8 *start = text;
    if (*text != 0) {
        do {
            ++text;
        } while (*text != 0);
    }
    return text - start;
}
