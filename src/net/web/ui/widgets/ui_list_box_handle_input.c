/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u32 web_input_get_action(s32 arg0, s32 arg1, s32 arg2);
extern void timer_reset(void *arg0);
extern s32 timer_elapsed(void *arg0);
extern s32 ui_focus_move(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4);
extern void assert_fail(const char *arg0, s32 arg1);
extern s32 ui_list_box_file_name[];

/* List box input: scrolls one row when the stick value of query 0x11 passes 0x2D and the repeat
   timer allows, or activates the box on one of four button queries. Returns 0 when it consumed
   the input, else 1. */
s32 ui_list_box_handle_input(u8 *list, s32 arg1)
{
    u8 *pad;
    s32 stick;
    s32 magnitude;
    s32 is_negative;

    pad = *(u8 **)(*(u8 **)(list + 0x80) + 4);
    if (*(s32 *)list == 0) {
        assert_fail(ui_list_box_file_name, 0x7B);
    }
    if (pad == 0) {
        assert_fail(ui_list_box_file_name, 0x7C);
    }
    if (arg1 == 0) {
        assert_fail(ui_list_box_file_name, 0x7D);
    }
    if (((s32 (*)(u8 *))(*(s32 *)(*(u8 **)(list + 0xB0) + 0x20)))(list) == 0) {
        return 1;
    }
    stick = ((s32 (*)(u8 *, s32))(*(s32 *)(*(u8 **)(pad + 0xD8) + 0x1C)))(pad, 0x11);
    if (stick != 0) {
        if (timer_elapsed(*(u8 **)(list + 0xD8)) >= 0xFB) {
            is_negative = stick < 0;
            magnitude = stick;
            if (is_negative) {
                magnitude = -stick;
            }
            if (magnitude >= 0x2E) {
                timer_reset(*(u8 **)(list + 0xD8));
                if (stick < 0) {
                    ((void (*)(u8 *, s32))(*(s32 *)(*(u8 **)(list + 0xB0) + 0x7C)))(list, -1);
                } else {
                    ((void (*)(u8 *, s32))(*(s32 *)(*(u8 **)(list + 0xB0) + 0x7C)))(list, 1);
                }
                return 0;
            }
        }
    }
    if (web_input_get_action(pad, 0x11, 0) != 0 || web_input_get_action(pad, 0x11, 1) != 0 ||
        web_input_get_action(pad, 0x11, 2) != 0 || web_input_get_action(pad, 0x11, 3) != 0) {
        stick = *(s32 *)*(u8 **)(list + 0x80);
        if (stick == 0) {
            assert_fail(ui_list_box_file_name, 0x9B);
        }
        return ui_focus_move(list, pad, stick, *(s32 *)list, arg1) == 0;
    }
    return 1;
}
