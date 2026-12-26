#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"

extern s32 save_dialog_level[];
extern void ui_play_sound(s32);

void func_L00_00654848(void) {
    save_dialog_level[0] = 0x1B;
    ui_play_sound(0xC);
}
