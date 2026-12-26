#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s64 offscreen_target_tex0;

/* Returns the 64-bit global `offscreen_target_tex0`. */
s64 offscreen_target_get_tex0(void) {
    return offscreen_target_tex0;
}
