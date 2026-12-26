#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 mem_copy_quadword_pairs(s32, void *, s32);
extern s32 scratchpad_moby_table_backup_short_view[];
#define D_242840 (D_242840_[0])

/* Copies the saved 0x3C0-byte table back to scratchpad at 0x70003A00. */
void moby_restore_scratch_table(void) {
    mem_copy_quadword_pairs(0x70003A00, &scratchpad_moby_table_backup, 0x3C0);
}
