#include "common.h"
#include "names/levels.h"

/* Returns the byte at +0x14A4 of the choice row. */
u8 mp_choice_row_get_wrap(void *row) {
    return *(u8 *)((u8 *)row + 5284);
}
