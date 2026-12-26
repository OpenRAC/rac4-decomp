#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_eight_toggle_flag_indices[];

/* Returns the flag byte index of an option on the eight-option screen. */
s32 mp_eight_toggle_screen_flag_index(s32 option) {
    return mp_eight_toggle_flag_indices[option];
}
