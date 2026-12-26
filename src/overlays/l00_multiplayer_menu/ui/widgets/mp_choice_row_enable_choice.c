#include "common.h"
#include "names/levels.h"

// Clear byte index of the table at +0x1464 when index is below the count +0x60.

typedef struct MpChoiceRow {
    char _p0[0x60];
    s32 choice_count;
    char _p64[0x1464 - 0x64];
    u8 is_disabled[1];
} MpChoiceRow;

/* Clears the disabled flag of the choice if the index is within the count. */
void mp_choice_row_enable_choice(MpChoiceRow *row, s32 index) {
    if (index < row->choice_count) {
        row->is_disabled[index] = 0;
    }
}
