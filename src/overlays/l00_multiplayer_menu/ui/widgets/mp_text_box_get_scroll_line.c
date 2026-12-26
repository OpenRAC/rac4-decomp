#include "common.h"
#include "names/levels.h"

/* Returns the first shown line. */
s32 mp_text_box_get_scroll_line(void *box) {
    return *(s32 *)((u8 *)box + 2928);
}
