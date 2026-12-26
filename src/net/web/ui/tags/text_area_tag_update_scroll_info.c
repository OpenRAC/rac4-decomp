/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(char *arg0, s32 arg1);
extern char str_text_area_tag_cpp[];

/* Updates the scroll bar of a text area: the thumb ratio at +0x160 and whether there are lines
   above or below the visible ones. */
void text_area_tag_update_scroll_info(u8 *tag) {
    s32 first_line;
    s32 visible_lines;
    s32 total_lines;
    *(s32 *)(tag + 0x160) = 0;
    if (*(s32 *)(tag + 0xF0) + *(s32 *)(tag + 0xFC) < *(s32 *)(tag + 0xF0)) {
        assert_fail(str_text_area_tag_cpp, 0x275);
    }
    visible_lines = *(s32 *)(tag + 0x100);
    total_lines = *(s32 *)(tag + 0xEC);
    if (visible_lines < total_lines) {
        *(f32 *)(tag + 0x160) = (f32)*(s32 *)(tag + 0xF4) / (f32)total_lines;
    }
    first_line = *(s32 *)(tag + 0xF0);
    if (first_line == 0) {
        *(s32 *)(tag + 0x11C) = 0;
    } else {
        *(s32 *)(tag + 0x11C) = 1;
    }
    if (first_line + visible_lines < total_lines + 1) {
        *(s32 *)(tag + 0x120) = 1;
    } else {
        *(s32 *)(tag + 0x120) = 0;
    }
}
