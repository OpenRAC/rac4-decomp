#include "common.h"
#include "names/levels.h"

// Call `gui_element_get_rect_parts_level` with the four words of arg1.

extern s32 gui_element_get_rect_parts_level(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4);

/* Fills the four words at the given pointer with the rectangle of the GUI element with this id,
   passing each word separately to the element lookup. */
s32 gui_element_get_rect_level(s32 element_id, s32 *rect) {
    return gui_element_get_rect_parts_level(element_id, rect, rect + 1, rect + 2, rect + 3);
}
