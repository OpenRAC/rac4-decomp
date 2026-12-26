#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 save_dialog_level[];
extern void fill_words(void *, s32, s32);

void save_dialog_level_clear(void) {
    fill_words(save_dialog_level, 0, 0x18);
}
