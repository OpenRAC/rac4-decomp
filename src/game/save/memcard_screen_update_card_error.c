#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 memcard_state[];
extern void memcard_screen_set_state(int);

/* Sets array fields to -1 and calls `memcard_screen_set_state`. */
void memcard_screen_update_card_error(void) {
    s32 val = -1;
    s32 *ptr = (s32 *)memcard_state;
    ptr[0x1CC / 4] = val;
    ptr[0x1D0 / 4] = val;
    memcard_screen_set_state(6);
}
