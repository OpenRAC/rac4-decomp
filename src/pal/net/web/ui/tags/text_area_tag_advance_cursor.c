/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "pal/net_text_layout.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"
extern char str_text_area_tag_cpp[];
#include "network_diagnostic.h"
extern void text_area_tag_move_line(void *, s8, s32);

/* Advances to the next text line when the saved column exceeds the current line. */
void text_area_tag_advance_cursor(NetTextContext *a0)
{
    s32 v = a0->fE0;
    s32 a1;
    s32 v1;

    a0->fD4 = v;
    if (v < 0)
        assert_fail(str_text_area_tag_cpp, 0x60F);
    a1 = a0->fF4;
    if (a0->f118[a1].f2 < a0->fE0) {
        if (a1 == (s32)((u32)a0->fF0 + (u32)a0->f100 - 1U)) {
            text_area_tag_move_line(a0, 0x7F, 1);
            return;
        }
        v1 = a1 + 1;
        a0->fF4 = v1;
        if (v1 >= a0->fBC)
            assert_fail(str_text_area_tag_cpp, 0x61A);
        text_area_tag_update_cursor(a0, (s32)a0->f80->f0);
    }
}
