#include "common.h"
#include "names/game.h"

/* Returns bits 2 to 7 of a layout header's flags word. */
s32 gui_layout_header_frame_rate(u32 flags) {
    return (flags >> 2) & 0x3F;
}
