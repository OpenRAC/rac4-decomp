/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct UiTable UiTable;

typedef struct {
    s32 f0;
    s32 input;
} UiElementContext;

typedef struct {
    u8 pad0[0x20];
    s32 (*is_focused)(UiTable *);
} UiTableVtable;

struct UiTable {
    s32 xml_node;
    u8 pad4[0x7C];
    UiElementContext *context;
    u8 pad84[0x2C];
    UiTableVtable *vtable;
    u8 padB4[0x8];
    s32 filled_row_count;
    u8 padC0[0xB8];
    s32 requires_activation;
    u8 pad17C[0x4];
    void *repeat_timer;
};

extern u32 web_input_get_action(s32, s32, s32);
extern void timer_reset(void *);
extern s32 timer_elapsed(void *);
extern s32 ui_table_move_focus();
extern void ui_table_follow_selected_link(void *, s32);
extern s32 ui_table_handle_cell_input(UiTable *, s32);
extern void ui_table_scroll(void *, s32, s32);
extern void ui_table_move_selection(void *, s32);
extern void assert_fail(char *, s32);
extern char str_grid_tag_cpp[];

/* Checks the object, runs its fB0->f20 callback, then polls input codes and dispatches to the matching handler. */
s32 ui_table_handle_input(UiTable *arg0, s32 arg1) {
    s32 s2;
    s32 s0;

    s2 = arg0->context->input;
    if (arg0->xml_node == 0) {
        assert_fail(str_grid_tag_cpp, 0x1F4);
    }
    if (s2 == 0) {
        assert_fail(str_grid_tag_cpp, 0x1F5);
    }
    if (arg1 == 0) {
        assert_fail(str_grid_tag_cpp, 0x1F6);
    }
    if (arg0->vtable->is_focused(arg0) == 0) {
        return 1;
    }
    if (arg0->requires_activation != 0) {
        return ui_table_handle_cell_input(arg0, arg1);
    }
    if (ui_table_move_focus(arg0, arg1) != 0) {
        return 0;
    }
    if (arg0->filled_row_count <= 0) {
        return 1;
    }
    s0 = web_input_get_action(s2, 0x11, 0xA);
    if (s0 != 0 || (s0 = web_input_get_action(s2, 0x11, 0xB)) != 0) {
        if (timer_elapsed(arg0->repeat_timer) > 0xFA && (s0 < 0 ? -s0 : s0) > 0x2D) {
            timer_reset(arg0->repeat_timer);
            if (s0 > 0) {
                ui_table_move_selection(arg0, 2);
            } else {
                ui_table_move_selection(arg0, -2);
            }
            return 0;
        }
    }
    s0 = web_input_get_action(s2, 0x11, 8);
    if (s0 != 0 || (s0 = web_input_get_action(s2, 0x11, 9)) != 0) {
        if (timer_elapsed(arg0->repeat_timer) > 0xFA && (s0 < 0 ? -s0 : s0) > 0x2D) {
            timer_reset(arg0->repeat_timer);
            if (s0 < 0) {
                ui_table_move_selection(arg0, -1);
            } else {
                ui_table_move_selection(arg0, 1);
            }
            return 0;
        }
    }
    if (web_input_get_action(s2, 0x11, 0x10) != 0) {
        ui_table_follow_selected_link(arg0, arg1);
        return 0;
    }
    if (web_input_get_action(s2, 0x11, 5) != 0) {
        ui_table_scroll(arg0, 1, 1);
        return 0;
    }
    if (web_input_get_action(s2, 0x11, 4) != 0) {
        ui_table_scroll(arg0, -1, 1);
        return 0;
    }
    return 1;
}
