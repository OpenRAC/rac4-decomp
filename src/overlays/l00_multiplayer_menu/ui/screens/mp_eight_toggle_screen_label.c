#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_eight_toggle_label_ids[];

/* Returns the text id of an option on the eight-option screen. */
s32 mp_eight_toggle_screen_label(s32 option) {
    return mp_eight_toggle_label_ids[option];
}
