/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 fill_words(s32, s32, s32);

/* Fills 0x3C0 bytes of scratchpad at 0x70003A00 with the value 0x40000000. */
void moby_clear_scratch_table(void) {
    fill_words(0x70003A00, 0x40000000, 0x3C0);
}
