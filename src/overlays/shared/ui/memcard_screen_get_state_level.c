#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 memcard_screen_state;

/* Returns the memory card screen's state. */
s32 memcard_screen_get_state_level(void) {
    return memcard_screen_state;
}
