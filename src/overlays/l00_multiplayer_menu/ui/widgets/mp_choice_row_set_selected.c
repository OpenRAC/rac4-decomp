#include "common.h"
#include "names/levels.h"

typedef struct MpChoiceRow {
    u8 pad0[0x60];
    s32 choice_count;
    u8 pad64[0x1400];
    u8 is_disabled[0x44];
    s32 selected_index;
    s32 previous_index;
} MpChoiceRow;

/* Moves the cursor to arg1, then to the nearest free entry before it, else after it (-1 if none). */
void mp_choice_row_set_selected(MpChoiceRow *arg0, s32 arg1) {
    if (arg1 >= 0 && arg1 < arg0->choice_count) {
        arg0->selected_index = arg1;
    }
    if (arg0->is_disabled[arg0->selected_index] == 1) {
        while (arg0->selected_index > 0) {
            arg0->selected_index--;
            if (arg0->is_disabled[arg0->selected_index] == 0) {
                arg0->previous_index = arg0->selected_index;
                return;
            }
        }
        while (arg0->selected_index < arg0->choice_count - 1) {
            arg0->selected_index++;
            if (arg0->is_disabled[arg0->selected_index] == 0) {
                arg0->previous_index = arg0->selected_index;
                return;
            }
        }
        arg0->selected_index = -1;
    }
    arg0->previous_index = arg0->selected_index;
}
