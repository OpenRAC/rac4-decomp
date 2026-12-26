/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u32 web_input_get_action(s32, s32, s32);
extern void assert_fail(char *arg0, s32 arg1);
extern s32 ui_focus_move();
extern char str_grid_tag_cpp[];

/* On the up, down, left or right input events (code 0x11, values 0 to 3), passes the widget to
   `ui_focus_move` and returns whether one was consumed. */
s32 ui_table_move_focus(u8 *self, s32 context)
{
    s32 input;
    s32 s1;

    input = *(u32 *)(*(u32 *)(self + 0x80) + 4);
    if (web_input_get_action(input, 0x11, 0) != 0
        || web_input_get_action(input, 0x11, 1) != 0
        || web_input_get_action(input, 0x11, 3) != 0
        || web_input_get_action(input, 0x11, 2) != 0) {
        s1 = *(u32 *)(*(u32 *)(self + 0x80));
        if (s1 == 0) {
            assert_fail(str_grid_tag_cpp, 0x16D);
        }
        return ui_focus_move(self, input, s1, *(s32 *)self, context);
    }
    return 0;
}
