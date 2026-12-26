#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 ui_play_sound(s32);
extern s32 save_dialog_short_view[];
#define D_30E9D8 (D_30E9D8_[0])

/* Puts the save dialog into state 0x1B, its leaving state, and calls `ui_play_sound` with 0xC. */
void save_dialog_close(void) {
    save_dialog_short = 0x1B;
    ui_play_sound(0xC);
}
