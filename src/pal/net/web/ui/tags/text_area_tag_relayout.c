/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "pal/net_text_layout.h"
#include "names/pal/net.h"
extern s32 text_area_tag_wrap_lines(NetTextContext *, u8 *, s32 *);
extern s32 text_area_tag_line_of_position(NetTextContext *, u8 *, s32);

/* Lays the text area out again: wraps the text, finds the cursor's line and scrolls so that line
   is visible. */
void text_area_tag_relayout(NetTextContext *tag)
{
    s32 line;
    s32 first_line;

    text_area_tag_reset_lines(tag);
    text_area_tag_wrap_lines(tag, tag->fB4, &tag->fCC);
    line = text_area_tag_line_of_position(tag, tag->fB4, tag->fD4);
    first_line = tag->fF0;
    tag->fF4 = line;
    if (line < first_line) {
        s32 cursor = line;
    again:
        line = first_line - 1;
        if (cursor < line) {
            first_line = line;
            goto again;
        }
        tag->fF0 = line;
    }
    text_area_tag_update_cursor(tag, (s32)tag->f80->f0);
}
