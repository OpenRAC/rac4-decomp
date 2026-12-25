#include "common.h"

/* Stores the old head word of record arg0 into its slot list, bumps the count, then calls func_00497EB8 when arg1 differs. */
extern void func_00497EB8(s32 arg0, s32 arg1);
extern u8 D_2F32B8[];

/* Changes a player's UI mode, first pushing the current one on the record's mode history. */
void func_00497FE8(s32 player, s32 mode) {
    s32 rec = player * 0x54;
    s32 old_mode = *(s32 *)(D_2F32B8 + rec);

    if (old_mode != mode) {
        *(s32 *)(D_2F32B8 + rec + *(s32 *)(D_2F32B8 + rec + 0x28) * 4 + 0x2C) = old_mode;
        *(s32 *)(D_2F32B8 + rec + 0x28) = *(s32 *)(D_2F32B8 + rec + 0x28) + 1;
        func_00497EB8(player, mode);
    }
}
