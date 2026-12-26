/* cflags: @ee296 -Os -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"

#include "network_diagnostic.h"
#include "pal/net_text_layout.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char str_text_area_tag_cpp[];

/* Move the viewport selection in response to vertical input. */
void text_area_tag_move_line(void *arg, s8 direction, s32 keepCursor)
{
    NetTextContext *viewport = arg;
    s32 selected;
    s32 top;
    s32 cursor;

    if (viewport->fC8++ < 3 && direction >= -0x78 && direction < 0x79)
        return;

    viewport->fC8 = 0;
    if (direction < 0) {
        selected = viewport->fF4;
        top = viewport->fF0;

        if (top < selected) {
            viewport->fF4 = selected - 1;
            if (keepCursor == 0) {
                cursor = viewport->fDC;
                viewport->fD4 = cursor;
                if (cursor < 0)
                    assert_fail(str_text_area_tag_cpp, 0x2A3);
            }
            text_area_tag_update_cursor(viewport, (s32)viewport->f80->f0);
            return;
        }
        if (top > 0) {
            viewport->fF0 = top - 1;
            viewport->fF4 = selected - 1;
            if (keepCursor == 0) {
                cursor = viewport->fDC;
                viewport->fD4 = cursor;
                if (cursor < 0)
                    assert_fail(str_text_area_tag_cpp, 0x2B0);
            }
            text_area_tag_update_cursor(viewport, (s32)viewport->f80->f0);
            return;
        }
    } else if (direction > 0) {
        top = viewport->fF0;
        selected = viewport->fF4;

        if (selected < top + viewport->fFC - 1) {
            viewport->fF4 = selected + 1;
            if (keepCursor == 0) {
                cursor = viewport->fE0;
                viewport->fD4 = cursor;
                if (cursor < 0)
                    assert_fail(str_text_area_tag_cpp, 0x2BF);
            }
            text_area_tag_update_cursor(viewport, (s32)viewport->f80->f0);
            return;
        }
        if (selected < viewport->fEC - 1) {
            viewport->fF0 = top + 1;
            viewport->fF4 = selected + 1;
            if (keepCursor == 0) {
                cursor = viewport->fE0;
                viewport->fD4 = cursor;
                if (cursor < 0)
                    assert_fail(str_text_area_tag_cpp, 0x2CC);
            }
            text_area_tag_update_cursor(viewport, (s32)viewport->f80->f0);
        }
    }
}
