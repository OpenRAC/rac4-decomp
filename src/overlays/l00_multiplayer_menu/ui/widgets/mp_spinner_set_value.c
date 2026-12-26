#include "common.h"
#include "names/levels.h"

// Set the value +0x60 to value clamped to [+0x68, +0x6C] (0 for value 0 in mode 1) and copy it to +0x64.

typedef struct MpSpinner {
    char _p0[0x60];
    s32 value;
    s32 previous_value;
    s32 min_value;
    s32 max_value;
    char _p70[0x74 - 0x70];
    u8 allow_zero;
} MpSpinner;

/* Sets the value clamped to the range (0 is allowed when the wrap byte is 1) and copies it to
   the previous value. */
void mp_spinner_set_value(MpSpinner *spinner, s32 value) {
    if (value == 0 && spinner->allow_zero == 1) {
        spinner->value = 0;
    } else if (spinner->max_value < value) {
        spinner->value = spinner->max_value;
    } else if (value < spinner->min_value) {
        spinner->value = spinner->min_value;
    } else {
        spinner->value = value;
    }
    spinner->previous_value = spinner->value;
}
