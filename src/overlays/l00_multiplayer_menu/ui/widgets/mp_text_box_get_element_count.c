#include "common.h"
#include "names/levels.h"

/* Returns the number of line elements. */
s32 mp_text_box_get_element_count(void *box) {
    return *(s32 *)((u8 *)box + 104);
}
