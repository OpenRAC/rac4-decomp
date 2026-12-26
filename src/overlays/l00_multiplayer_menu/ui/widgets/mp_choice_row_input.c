#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 f0[0x60];
    s32 choice_count;
    char choices[0x40][0x50];
    u8 is_disabled[0x40];
    u8 is_wrapping;
    s32 selected_index;
    s32 previous_index;
} MpChoiceRow;

extern s32 mp_menu_play_sound(s32 identifier);

// Moves the menu selection past entries flagged 1 and plays a sound if it changes.
s32 mp_choice_row_input(MpChoiceRow *arg0, s32 arg1) {
    s32 i;

    i = (arg0->previous_index = arg0->selected_index);
    if (arg1 == 3) {
        do {
            if (i > 0) {
                i--;
            } else if (arg0->is_wrapping == 1) {
                i = arg0->choice_count - 1;
            } else {
                i = arg0->selected_index;
                break;
            }
        } while (arg0->is_disabled[i] == 1);
    } else if (arg1 == 4 || arg1 == 7) {
        do {
            if (i < arg0->choice_count - 1) {
                i++;
            } else if (arg0->is_wrapping == 1) {
                i = 0;
            } else {
                i = arg0->selected_index;
                break;
            }
        } while (arg0->is_disabled[i] == 1);
    }

    if (i != arg0->selected_index) {
        arg0->selected_index = i;
        mp_menu_play_sound(5);
        return 1;
    }
    return 0;
}
