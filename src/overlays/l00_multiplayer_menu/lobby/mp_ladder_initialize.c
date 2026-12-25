#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006D6520 (src/levels/39_multiplayer_menu/L39_006D4ED8.c, GPL-3.0), the same code in both games. */

typedef struct {
    s8 f0;
    u8 pad1[3];
    s32 f4;
    s8 f8;
    u8 pad9[3];
    s32 fC;
    s32 f10;
    s8 f14;
    s8 f15;
} Ladder;
/* Initializes the ladder object's fields and returns it. */
Ladder *mp_ladder_initialize(Ladder *ladder) {
    ladder->f0 = 0;
    ladder->f4 = -1;
    ladder->f8 = 0;
    ladder->fC = -1;
    ladder->f10 = -1;
    ladder->f14 = 0;
    ladder->f15 = 0;
    return ladder;
}
