#include "common.h"
#include "names/levels.h"

/* Sets the on/off byte and returns the previous value. */
u8 mp_toggle_row_set_value(u8 *row, u8 value) {
    u8 old = row[0x5C];
    row[0x5C] = value;
    return old;
}
