/* cflags: -G0 */
/* C adapted from rac3-decomp func_003E69F0 (NTSC-U func_003E68A8, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

extern s32 fill_words();
/* Empties an element table: clears its 1024 entries and its count. */
void gui_element_table_clear(u8 *table) {
    fill_words((s32)(table + 8), 0, 0x2000);
    *(s32 *)(table + 4) = 0;
}
