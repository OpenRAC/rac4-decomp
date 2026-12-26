#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 save_dialog_short_view[];
#define D_30E9D8 (D_30E9D8_[0])

/* Zeroes the 0x18 bytes of the save dialog state. */
void save_dialog_clear(void) {
    fill_words(&save_dialog_short, 0, 0x18);
}
