#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 unk0;
    s32 selected_slot;
    u8 pad8[0x10];
} SaveDialog;

extern s32 index_step_previous(s32 *current, s32 count, s32 (*predicate)(void));
extern s32 index_step_next(s32 *current, s32 count, s32 (*predicate)(void));
extern s32 ui_take_menu_button(s32 arg0);
extern void save_dialog_show_message(s32 arg0, s32 arg1);
extern void save_select_exit(void);
extern void func_004CAEC0(s32 arg0);
extern void save_select_place_cursor(s32 index);
extern s32 save_slot_is_used(s32 arg0);
extern s32 save_slot_is_selectable(void);
extern void sound_update(void);
extern s32 sound_play_by_index(u32 index, s32 param_a, s32 param_b);

s32 save_menu_mode = -1;
s32 save_dialog_answer_value = 1;
extern u8 D_0021EE18;
extern s32 memcard_state[][8];
extern SaveDialog save_dialog;

/* Handles the buttons on the save slot list: cancel leaves, confirm picks the next dialog state
   from the save/load mode and whether the slot is used, and up/down move the selected slot. */
void save_select_handle_input(void) {
    s32 result = 0;
    s32 flag;
    s32 next_state;

    switch (ui_take_menu_button(6)) {
    case 2:
    case 13:
        save_select_exit();
        break;
    case 1:
        flag = save_menu_mode;
        if (flag == 1) {
            if (save_slot_is_used(save_dialog.selected_slot) != 0) {
                sound_play_by_index(14, 0, 0);
                save_dialog_show_message(14, 0);
                break;
            }
            if (D_0021EE18 != 0) {
                save_dialog_answer_value = flag;
                save_dialog_show_message(2, 0);
            } else {
                next_state = 13;
                goto set_mode;
            }
        } else if (D_0021EE18 != 0) {
            save_dialog_answer_value = memcard_state[save_dialog.selected_slot][19];
            save_dialog_show_message(2, 0);
        } else {
            next_state = 23;
        set_mode:
            save_dialog_show_message(next_state, 0);
        }
        sound_play_by_index(7, 0, 0);
        break;
    case 5:
        func_004CAEC0(save_dialog.selected_slot);
        result = index_step_previous(&save_dialog.selected_slot, 4, save_slot_is_selectable);
        save_select_place_cursor(save_dialog.selected_slot);
        break;
    case 6:
        func_004CAEC0(save_dialog.selected_slot);
        result = index_step_next(&save_dialog.selected_slot, 4, save_slot_is_selectable);
        save_select_place_cursor(save_dialog.selected_slot);
        break;
    }
    if (result != 0) {
        sound_play_by_index(0, 0, 0);
        sound_update();
    }
}
