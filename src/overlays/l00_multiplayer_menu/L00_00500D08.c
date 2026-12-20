/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004C4F08 (src/levels/39_multiplayer_menu/L39_004C4EF8.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

extern s32 D_00499700[];

s32 func_L00_00500D08(s64 arg0) {
    D_00499700[0] |= arg0;
    return 1;
}
