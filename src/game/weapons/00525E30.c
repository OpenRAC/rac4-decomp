#include "common.h"
#include "names/game_data.h"
/* Ported from rac3-decomp's func_L39_00647A20 (src/levels/shared/L39_00646980.c, GPL-3.0), the same code in both games. */

typedef struct {
    s32 ids[8];
} IdList;
extern IdList fallback_weapon_ids;
extern s32 func_00546A20(s32);
/* Returns the first of eight listed weapon ids that is allowed, or 1 when none is. */
s32 func_00525E30(void) {
    IdList list = fallback_weapon_ids;
    s32 *candidate = list.ids;
    s32 i;
    s32 weapon_id = 0x1;
    for (i = 0; i < 8; i++) {
        if (func_00546A20(*candidate) != 0) {
            weapon_id = *candidate;
            break;
        }
        candidate++;
    }
    return weapon_id;
}
