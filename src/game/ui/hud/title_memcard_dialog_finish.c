#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 title_card_dialog_frames = 0;
extern s32 title_card_dialog_step;

// Sets `title_card_dialog_frames` to 0 and `title_card_dialog_step` to 4.
void title_memcard_dialog_finish(void) {
    title_card_dialog_frames = 0;
    title_card_dialog_step = 4;
}
