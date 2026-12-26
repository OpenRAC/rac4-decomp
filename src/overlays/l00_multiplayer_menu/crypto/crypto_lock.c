#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004BECC0 (src/levels/39_multiplayer_menu/L39_004BECC0.c, GPL-3.0), the same code in both games. */

extern s32 (*crypto_locking_callback[])(s32, s32, char *, s32);
/* Runs the installed lock callback and returns its result, or 1 when locking is not set up. */
s32 crypto_lock(s32 mode, s32 type, char *file, s32 line) {
    s32 (*callback)(s32, s32, char *, s32) = crypto_locking_callback[0];
    s32 result;
    do {
        result = 1;
        if (callback == 0) {
            break;
        }
        result = callback(mode, type, file, line);
    } while (0);
    return result;
}
