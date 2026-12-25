#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_30E9D8_[];
#define D_30E9D8 (D_30E9D8_[0])

/* Zeroes the 0x18-byte record at D_0030E9D8. */
void gui_clear_state_0030E9D8(void) {
    fill_words(&D_30E9D8, 0, 0x18);
}
