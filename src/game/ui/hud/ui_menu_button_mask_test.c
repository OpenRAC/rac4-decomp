#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_menu_button_masks[];

/* Tests the buttons against mask number index (of 15); number 0 stands for no button held. */
s32 ui_menu_button_mask_test(s32 buttons, s32 index)
{
    if ((u32)index >= 15) {
        return 0;
    }
    if (index == 0) {
        return buttons == 0;
    }
    return (buttons & ui_menu_button_masks[index]) != 0;
}
