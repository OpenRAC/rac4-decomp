/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004C4F08 (src/levels/39_multiplayer_menu/L39_004C4EF8.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_algorithm_flags[];

/* Adds the given bits to the enabled algorithm flags and returns 1. */
s32 ssl_enable_algorithms(s64 flags) {
    ssl_algorithm_flags[0] |= flags;
    return 1;
}
