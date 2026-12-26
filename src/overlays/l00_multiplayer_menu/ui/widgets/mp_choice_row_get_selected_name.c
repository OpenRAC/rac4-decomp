#include "common.h"
#include "names/levels.h"

// Address of entry +0x14A8 (0x50 bytes each) of the table at +0x64.

typedef struct ChoiceName {
    char _p0[0x50];
} ChoiceName;

typedef struct MpChoiceRow {
    char _p0[0x64];
    ChoiceName choices[1];
    char _pB4[0x14A8 - 0xB4];
    s32 selected_index;
} MpChoiceRow;

/* Returns the name string of the selected choice. */
ChoiceName *mp_choice_row_get_selected_name(MpChoiceRow *row) {
    return &row->choices[row->selected_index];
}
