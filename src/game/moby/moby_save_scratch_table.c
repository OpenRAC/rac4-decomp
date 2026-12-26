#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 mem_copy_quadword_pairs(void *, s32, s32);
extern s32 scratchpad_moby_table_backup_short_view[];
#define D_242840 (D_242840_[0])

/* Copies the 0x3C0-byte scratchpad table at 0x70003A00 to memory. */
void moby_save_scratch_table(void) {
    mem_copy_quadword_pairs(&scratchpad_moby_table_backup, 0x70003A00, 0x3C0);
}
