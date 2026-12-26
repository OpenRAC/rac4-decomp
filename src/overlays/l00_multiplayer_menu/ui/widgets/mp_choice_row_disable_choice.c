/* cflags: -O2 -G8 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x60];
    s32 count;
    u8 pad64[0x1400];
    u8 disabled[0x44];
    s32 selected;
} ChoiceRow;

/* Disables a choice and, if it was selected, moves the selection to the nearest enabled one
   before or after it (-1 if none). */
void mp_choice_row_disable_choice(ChoiceRow *row, s32 index) {
    if (index < row->count) {
        row->disabled[index] = 1;
        if (row->selected == index) {
            while (row->selected > 0) {
                row->selected--;
                if (!row->disabled[row->selected]) {
                    return;
                }
            }
            while (row->selected < row->count - 1) {
                row->selected++;
                if (!row->disabled[row->selected]) {
                    return;
                }
            }
            row->selected = -1;
        }
    }
}
