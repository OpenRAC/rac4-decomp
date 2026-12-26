/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void text_area_tag_update_cursor(void *p, s32 a1);
extern void assert_fail(char *arg0, s32 arg1);
extern void text_area_tag_move_line(void *arg0, s8 arg1, s32 arg2);

extern char str_text_area_tag_cpp[];

/* Sets the cursor to the position at +0xE0 and, if that is past the current line's end, moves to
   the next line, scrolling when it is the last visible one. */
void text_area_tag_advance_cursor(u8 *tag) {
    s32 cursor;
    s32 line;

    cursor = *(s32 *)(tag + 0xE0);
    *(s32 *)(tag + 0xD4) = cursor;
    if (cursor < 0) {
        assert_fail(str_text_area_tag_cpp, 0x60F);
    }
    line = *(s32 *)(tag + 0xF4);
    if (*(s16 *)(*(s32 *)(tag + 0x118) + line * 0xC + 2) < *(s32 *)(tag + 0xE0)) {
        if (line == *(s32 *)(tag + 0xF0) + *(s32 *)(tag + 0x100) - 1) {
            text_area_tag_move_line(tag, 0x7F, 1);
            return;
        }
        *(s32 *)(tag + 0xF4) = line + 1;
        if (*(s32 *)(tag + 0xF4) >= *(s32 *)(tag + 0xBC)) {
            assert_fail(str_text_area_tag_cpp, 0x61A);
        }
        text_area_tag_update_cursor(tag, **(s32 **)(tag + 0x80));
    }
}
