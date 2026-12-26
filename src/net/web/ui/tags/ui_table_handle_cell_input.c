/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"

extern u32 web_input_get_action(s32, s32, s32);
extern s32 ui_table_move_focus();
extern void ui_table_follow_selected_link(void *, s32);
extern void ui_table_scroll(void *, s32, s32);
extern void ui_table_move_selection(void *, s32);

typedef struct {
    s32 f0;
    s32 input;
} Inner;

typedef struct {
    u8 pad0[0x80];
    Inner *context;
    u8 pad84[0x38];
    s32 visible_row_count;
    u8 padC0[0xBC];
    s32 is_navigating_cells;
} Obj;

// Steps the object's state from the events reported for it and returns 1 when none applied.
s32 ui_table_handle_cell_input(Obj *arg0, s32 arg1) {
    s32 s0;
    s32 a1;

    s0 = arg0->context->input;
    if (arg0->is_navigating_cells == 0) {
        if (ui_table_move_focus() != 0) {
            return 0;
        }
        if (arg0->visible_row_count <= 0) {
            return 1;
        }
        if (web_input_get_action(s0, 0x11, 0x10) != 0) {
            arg0->is_navigating_cells = 1;
            return 0;
        }
        return 1;
    }
    if (web_input_get_action(s0, 0x11, 0x11) != 0) {
        arg0->is_navigating_cells = 0;
        return 0;
    }
    if (web_input_get_action(s0, 0x11, 2) != 0) {
        ui_table_move_selection(arg0, -2);
        return 0;
    }
    if (web_input_get_action(s0, 0x11, 3) != 0) {
        ui_table_move_selection(arg0, 2);
        return 0;
    }
    if (web_input_get_action(s0, 0x11, 0) != 0) {
        ui_table_move_selection(arg0, -1);
        return 0;
    }
    if (web_input_get_action(s0, 0x11, 1) != 0) {
        ui_table_move_selection(arg0, 1);
        return 0;
    }
    if (web_input_get_action(s0, 0x11, 0x10) != 0) {
        ui_table_follow_selected_link(arg0, arg1);
        return 0;
    }
    if (web_input_get_action(s0, 0x11, 5) != 0) {
        ui_table_scroll(arg0, 1, 1);
        return 0;
    }
    if (web_input_get_action(s0, 0x11, 4) != 0) {
        ui_table_scroll(arg0, -1, 1);
        return 0;
    }
    return 1;
}
