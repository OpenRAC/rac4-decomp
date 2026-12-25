#include "common.h"

/* Sets the on/off byte and returns the previous value. */
u8 func_L00_00711600(u8 *row, u8 value) {
    u8 old = row[0x5C];
    row[0x5C] = value;
    return old;
}
