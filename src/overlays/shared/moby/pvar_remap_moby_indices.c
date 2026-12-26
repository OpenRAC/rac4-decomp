#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 level_asset_pointers[];

/* For each fixup, replaces the level index stored inside a pvars block with the matching moby
   index from the order table. */
void pvar_remap_moby_indices(s32 *fixups, u8 *block_table, s32 *index_map) {
    while (fixups[0] >= 0) {
        s32 *p = (s32 *)((fixups[0] << 3) + (u32)block_table);
        s32 off = fixups[1];
        s32 v = p[0];

        if (v >= level_asset_pointers[8]) {
            s32 *dst = (s32 *)(v + off);
            s32 x = dst[0];

            if (x >= 0) {
                dst[0] = *(s16 *)((x << 1) + *(s32 *)index_map);
            }
        }
        fixups += 2;
    }
}
