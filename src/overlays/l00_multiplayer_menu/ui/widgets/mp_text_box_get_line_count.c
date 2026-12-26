#include "common.h"
#include "names/levels.h"

/* Returns the number of wrapped lines. */
s32 mp_text_box_get_line_count(void *box) {
    return *(s32 *)((u8 *)box + 2924);
}
