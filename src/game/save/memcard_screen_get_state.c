#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 memcard_screen_state;

/* Returns the memory card screen state. */
s32 memcard_screen_get_state(void) {
    return memcard_screen_state;
}
