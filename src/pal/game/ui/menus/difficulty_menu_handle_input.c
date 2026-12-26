#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 difficulty_menu_screens[];
extern s32 *difficulty_menu_entries_pal[];
extern s32 gui_context_current_pal(void);
extern void ui_player_set_lock_owner_pal(s32, s32, s32);
extern s32 ui_take_menu_button(s32);
extern void difficulty_menu_gray_row(s32);
extern s32 index_step_previous(void *, s32, void *);
extern s32 index_step_next(void *, s32, void *);
extern void difficulty_menu_row_is_allowed(void);
extern void difficulty_menu_highlight_row(s32);
extern void sound_play_by_index(s32, s32, s32);
extern void sound_update(void);

/* Handles the buttons on the difficulty screen: confirm runs the selected row's action, cancel
   calls the callback with -1, up and down move among the allowed rows. */
void difficulty_menu_handle_input(void) {
    s32 index = gui_context_current_pal();
    s32 *record = difficulty_menu_screens + index * 7;
    s32 result = 0;
    s32 mode;
    s32 value;
    s32 *entry;

    ui_player_set_lock_owner_pal(index, 3, 4);
    mode = ui_take_menu_button(4);
    switch (mode) {
    case 1:
        value = record[1];
        if (value >= 0) {
            entry = (s32 *)((u8 *)difficulty_menu_entries_pal + value * 0x18);
            ((void (*)(u32))entry[3])(0xFFFFFFFFU);
        }
        break;
    case 2:
        ((void (*)(u32))record[4])(0xFFFFFFFFU);
        break;
    case 5:
        if (record[1] >= 0) {
            difficulty_menu_gray_row(record[1]);
            result = index_step_previous(record + 1, 5, difficulty_menu_row_is_allowed);
            goto case6;
        }
        break;
    case 6:
        if (record[1] >= 0) {
            difficulty_menu_gray_row(record[1]);
            result = index_step_next(record + 1, 5, difficulty_menu_row_is_allowed);
        }
        break;
    }
case6:
    if (result != 0) {
        difficulty_menu_highlight_row(record[1]);
        record[2] |= 1;
        sound_play_by_index(0x12, 0, 0);
        sound_update();
    }
}
