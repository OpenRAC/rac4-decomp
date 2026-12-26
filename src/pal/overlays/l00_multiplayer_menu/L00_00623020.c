#include "common.h"
#include "names/pal/level_00.h"

extern s32 ui_menu_button_masks[];

s32 func_L00_00623020(s32 buttons, s32 index)
{
    if ((u32)index >= 15) {
        return 0;
    }
    if (index == 0) {
        return buttons == 0;
    }
    return (buttons & ui_menu_button_masks[index]) != 0;
}
