#include "common.h"
#include "names/levels.h"

/* Stores the value element handle. */
void mp_choice_row_set_value_element(void *row, s32 element) {
    *(s32 *)((u8 *)row + 92) = element;
}
