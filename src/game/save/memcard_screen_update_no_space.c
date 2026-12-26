#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void memcard_screen_set_state(int);
extern u8 memcard_state[];
/* Calls `memcard_screen_set_state` with 4, or with 5 when the block at `memcard_state` has its word at 8 equal to 2 and its word at 0x10 set. */
void memcard_screen_update_no_space(void) {
    u8 *base;

    base = memcard_state;
    if (*(s32 *)(base + 8) != 2) {
        memcard_screen_set_state(4);
    } else if (*(s32 *)(base + 0x10) != 0) {
        memcard_screen_set_state(5);
    }
}
