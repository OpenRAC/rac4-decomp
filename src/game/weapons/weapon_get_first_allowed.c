#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
/* Ported from rac3-decomp's func_L39_00647A20 (src/levels/shared/L39_00646980.c, GPL-3.0), the same code in both games. */

typedef struct {
    s32 ids[8];
} IdList;
extern IdList fallback_weapon_ids;
extern s32 match_rules_allow_item(s32);
/* Returns the first of eight listed weapon ids that is allowed, or 1 when none is. */
s32 weapon_get_first_allowed(void) {
    IdList list = fallback_weapon_ids;
    s32 *candidate = list.ids;
    s32 i;
    s32 weapon_id = 0x1;
    for (i = 0; i < 8; i++) {
        if (match_rules_allow_item(*candidate) != 0) {
            weapon_id = *candidate;
            break;
        }
        candidate++;
    }
    return weapon_id;
}
