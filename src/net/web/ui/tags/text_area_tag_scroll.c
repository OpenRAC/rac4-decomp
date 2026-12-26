/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

extern void text_area_tag_move_line(void *, s8, s32);
// Forwards the signed byte and a zero flag to the object helper.
void text_area_tag_scroll(void *p, s8 value) {
    text_area_tag_move_line(p, value, 0);
}
