#include "common.h"
#include "names/game.h"

/* Sets bit 16 of an element's option word (group layout skips children with it) and returns 0. */
s32 gui_frame_set_skip_layout(s32 *element) {
    element[3] = element[3] | 0x10000;
    return 0;
}
