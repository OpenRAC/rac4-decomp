#include "common.h"
#include "names/levels.h"

// True when +0x14A8 and +0x14AC differ.

typedef struct MpChoiceRow {
    char _p0[0x14A8];
    s32 selected_index;
    s32 previous_index;
} MpChoiceRow;

/* Returns whether the selection differs from the previously stored one. */
s32 mp_choice_row_selection_changed(MpChoiceRow *row) {
    return row->selected_index != row->previous_index;
}
