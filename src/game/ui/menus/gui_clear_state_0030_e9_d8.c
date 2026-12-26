#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 save_dialog_short_view[];
#define D_30E9D8 (D_30E9D8_[0])

/* Zeroes the 0x18-byte record at `save_dialog`. */
void gui_clear_state_0030E9D8(void) {
    fill_words(&save_dialog_short, 0, 0x18);
}
