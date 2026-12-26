#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_menu_button_mask_test(s32, s32);
extern s32 ui_menu_button_masks[];

/* Returns the index of the first of 15 button tests that matches the mask, with entries of value
   0x100 reported as 13; 0 if none match. */
s32 ui_menu_button_from_mask(s32 mask) {
    s32 i;

    for (i = 0; i < 15; i++) {
        if (ui_menu_button_mask_test(mask, i) != 0) {
            if (ui_menu_button_masks[i] != 0x100) {
                return i;
            }
            return 13;
        }
    }
    return 0;
}
