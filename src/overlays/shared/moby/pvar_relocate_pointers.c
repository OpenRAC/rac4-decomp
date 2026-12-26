#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 level_asset_pointers[];

/* For each fixup, turns a block-relative offset inside a pvars block into an address by adding
   the block's own address. */
void pvar_relocate_pointers(s32 *fixups, u8 *block_table) {
    while (fixups[0] >= 0) {
        s32 *p = (s32 *)((fixups[0] << 3) + (u32)block_table);
        s32 off = fixups[1];
        s32 v = p[0];

        if (v >= level_asset_pointers[8]) {
            *(s32 *)(v + off) += v;
        }
        fixups += 2;
    }
}
