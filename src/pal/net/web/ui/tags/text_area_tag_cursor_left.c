/* cflags: @ee296 -Os -G0 */
#include "pal/net_text_layout.h"
#include "names/pal/net.h"

extern void text_area_tag_move_line(void *, s8, s32);

/* Moves the text area's cursor to the position at +0xE4, going up a line or scrolling when it
   falls before the current line. */
void text_area_tag_cursor_left(NetTextContext *tag) {
    s32 line = tag->fF4;
    NetTextLine *lines = tag->f118;
    s32 cursor = tag->fE4;
    tag->fD4 = cursor;
    if (cursor < lines[line].f0) {
        if (line > 0) {
            if (line == tag->fF0) {
                text_area_tag_move_line(tag, -0x7F, 1);
                return;
            } else {
                tag->fF4 = line - 1;
                text_area_tag_update_cursor(tag, (s32)tag->f80->f0);
                return;
            }
        }
    } else {
        text_area_tag_update_cursor(tag, (s32)tag->f80->f0);
    }
}
