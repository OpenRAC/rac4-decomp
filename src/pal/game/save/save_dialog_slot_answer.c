#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 save_dialog_selected_slot[];
extern s32 memcard_state_pal[][8];
s32 save_dialog_answer_value = 0;
extern void save_dialog_show_message(s32, s32);

/* Yes goes to dialog state 2 after copying field 19 of the selected slot's record into
   `save_dialog_answer_value`; no returns to state 1. */
void save_dialog_slot_answer(s32 arg0)
{
    if (arg0 != 0) {
        save_dialog_answer_value = memcard_state_pal[save_dialog_selected_slot[0]][19];
        save_dialog_show_message(2, 0);
    } else {
        save_dialog_show_message(1, 0);
    }
}
