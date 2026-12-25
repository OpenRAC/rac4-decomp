#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004BECC0 (src/levels/39_multiplayer_menu/L39_004BECC0.c, GPL-3.0), the same code in both games. */

extern s32 (*crypto_locking_callback[])(void);
/* Runs the installed lock callback and returns its result, or 1 when locking is not set up. */
s32 crypto_lock(void) {
    s32 (*callback)(void) = crypto_locking_callback[0];
    s32 result;
    do {
        result = 1;
        if (callback == 0) {
            break;
        }
        result = callback();
    } while (0);
    return result;
}
