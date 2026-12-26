/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 *level_areas[];
extern u8 *D_00222C14[];
extern void enemy_zone_targets_refresh(s32);

/* from rac3-decomp's func_L10_004399A0 */
s32 nav_area_list_has_value(s32 target, s32 zone) {
    s32 i;
    u8 *rec;
    s32 *p;
    s32 count;
    s32 *q;
    if (zone >= 0) {
        q = level_areas[0];
        if (!(zone < q[0])) {
            return 0;
        }
    } else {
        return 0;
    }
    enemy_zone_targets_refresh(zone);
    p = (s32 *)(D_00222C14[0] + zone * 0xE0);
    count = ((u8 *)p)[4];
    if (count == 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        if (p[0] != 0 && p[0] == target) {
            return 1;
        }
        p += 2;
    }
    return 0;
}
