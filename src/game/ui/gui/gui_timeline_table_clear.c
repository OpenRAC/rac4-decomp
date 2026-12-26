#include "common.h"
#include "names/game.h"

extern void fill_words(void *p, s32 v, s32 n);

// Clears 0x180 bytes starting at +8, then zeroes the word at +4.
void gui_timeline_table_clear(void *arg0) {
    fill_words((u8 *)arg0 + 8, 0, 0x180);
    ((s32 *)arg0)[1] = 0;
}
