#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern u8 *level_block_tables[];
extern s32 *D_00222420;
extern s32 *D_00222424;

/* Relocates a loaded block: its three header words are offsets from the block, giving `level_block_tables`[0] and the
   two tables D_00222420 and D_00222424 (null when the offset is 0). Each table holds a count in word 0 and,
   from byte 0x1C, 16-byte entries whose first word is an offset made absolute by adding the table's address. */
void level_block_relocate_tables(s32 *block) {
    s32 i;

    if (block[0] != 0) {
        level_block_tables[0] = (u8 *)block + block[0];
    }
    if (block[1] != 0) {
        D_00222420 = (s32 *)((u8 *)block + block[1]);
        for (i = 0; i < D_00222420[0]; i++) {
            u8 *entries = (u8 *)D_00222420 + 0x1C;
            *(s32 *)(entries + (i << 4)) = (s32)D_00222420 + *(s32 *)(entries + (i << 4));
        }
    } else {
        D_00222420 = 0;
    }
    if (block[2] != 0) {
        D_00222424 = (s32 *)((u8 *)block + block[2]);
        for (i = 0; i < D_00222424[0]; i++) {
            u8 *entries = (u8 *)D_00222424 + 0x1C;
            *(s32 *)(entries + (i << 4)) = (s32)D_00222424 + *(s32 *)(entries + (i << 4));
        }
    } else {
        D_00222424 = 0;
    }
}
