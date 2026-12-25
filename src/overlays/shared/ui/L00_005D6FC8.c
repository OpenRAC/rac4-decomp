#include "common.h"
#include "names/resident_data.h"

extern s32 memcard_screen_state;

/* Returns the memory card screen's state. */
s32 func_L00_005D6FC8(void) {
    return memcard_screen_state;
}
