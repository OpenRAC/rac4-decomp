#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C4F30 (src/levels/39_multiplayer_menu/L39_004C4EF8.c, GPL-3.0), the same code in both games. */

extern s32 ssl_algorithm_flags[];
extern s32 ssl_algorithm_flags[];
/* Returns which of the given algorithm flags are enabled. */
s32 ssl_test_algorithms(s64 flags) {
    return ssl_algorithm_flags[0] & flags;
}
