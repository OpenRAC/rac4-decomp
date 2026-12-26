#include "common.h"
#include "names/core.h"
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

extern char *libc_strncpy(char *, char *, s32);

// Copies up to 0x40 names into the menu object's table, clears their flags and resets the selection.
s32 mp_choice_row_set_choices(MpChoiceRow *row, s32 count, char **names) {
    s32 i;

    row->choice_count = count;
    if (count > 0x40) {
        row->choice_count = 0x40;
    }
    for (i = 0; i < row->choice_count; i++) {
        if (names[i] != 0) {
            libc_strncpy(row->choices[i], names[i], 0x50);
            row->choices[i][0x4F] = 0;
            row->is_disabled[i] = 0;
        } else {
            row->choices[i][0] = 0;
            row->is_disabled[i] = 0;
        }
    }
    if (row->choice_count > 0) {
        row->selected_index = 0;
    } else {
        row->selected_index = -1;
    }
    row->previous_index = row->selected_index;
    return row->choice_count;
}
