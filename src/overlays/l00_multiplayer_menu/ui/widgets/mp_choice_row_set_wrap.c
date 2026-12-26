#include "common.h"
#include "names/levels.h"

/* Sets the byte at +0x14A4 of the choice row. */
void mp_choice_row_set_wrap(void *row, s8 value) {
    *(s8 *)((u8 *)row + 5284) = value;
}
