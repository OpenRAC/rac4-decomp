#include "common.h"
#include "names/levels.h"

/* Returns the on/off byte. */
u8 mp_toggle_row_get_value(void *row) {
    return *(u8 *)((u8 *)row + 92);
}
