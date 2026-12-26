#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void memcard_screen_set_state(int);
extern u8 memcard_state[];

// Calls `memcard_screen_set_state` with 0x13 or 0xB when the state at 0x1C4 is 2 and the field at 0x1CC is negative.
void memcard_screen_update_wait_format(void) {
    s32 *ptr = (s32 *)memcard_state;

    if (ptr[0x1C4 / 4] == 2 && ptr[0x1CC / 4] < 0) {
        if (ptr[0x1D4 / 4] != 0) {
            memcard_screen_set_state(0x13);
        } else {
            memcard_screen_set_state(0xB);
        }
    }
}
