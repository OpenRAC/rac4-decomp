#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct SaveDialog {
    s32 f0, selected_slot, flags;
} SaveDialog;
extern SaveDialog save_dialog[];
extern s32 save_slot_is_selectable(s32);
extern void save_slot_redraw(s32), save_select_place_cursor(s32), ui_box_hide(s32, s32), ui_box_set_corners(s32, s32, s32), ui_box_show(s32, s32);
/* When the refresh bit is set, validates the selected slot, redraws the four slots, picks the
   first used slot if none is selected, updates the cursor and clears the bit. */
void save_select_refresh(void)
{
    if (save_dialog[0].flags & 1) {
        s32 i;
        if (save_dialog[0].selected_slot != -1) {
            if (!save_slot_is_selectable(save_dialog[0].selected_slot))
                save_dialog[0].selected_slot = -1;
        }
        i = 0;
        do {
            save_slot_redraw(i);
            if (save_dialog[0].selected_slot == -1 && save_slot_is_selectable(i))
                save_dialog[0].selected_slot = i;
            i++;
        } while (i < 4);
        if (save_dialog[0].selected_slot == -1)
            ui_box_hide(0, 0);
        else {
            ui_box_set_corners(0, 0, 1);
            ui_box_show(0, 0);
        }
        save_select_place_cursor(save_dialog[0].selected_slot);
        save_dialog[0].flags &= ~1;
    }
}
