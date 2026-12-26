/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct UiListRow UiListRow;
typedef struct UiList UiList;
struct UiList {
    char _p0[0x54];
    s32 selected_row;
};
struct UiListRow {
    char _p0[0x8];
    s32 data;
};

s32 ui_id_offset(void *, s32);
s32 cheat_menu_row_color(s32);
s32 gui_element_set_color(s32, s32);

/* Row callback of the cheat menu: colors the row's two widgets, highlighted when selected. */
void cheat_menu_draw_row(UiList *arg0, UiListRow *arg1, s32 arg2) {
    s32 temp_s0_3;
    s32 temp_s1;
    s32 temp_s2;
    void *temp_s0;
    void *temp_s0_2;

    temp_s2 = arg1->data;
    if (arg2 == arg0->selected_row) {
        temp_s0 = (char *)arg1 + 0x4;
        gui_element_set_color(ui_id_offset(temp_s0, 3), 0x80D0D0D0);
        gui_element_set_color(ui_id_offset(temp_s0, 2), 0x80D0D0D0);
        return;
    }
    temp_s0_2 = (char *)arg1 + 0x4;
    temp_s1 = ui_id_offset(temp_s0_2, 3);
    gui_element_set_color(temp_s1, cheat_menu_row_color(temp_s2));
    temp_s0_3 = ui_id_offset(temp_s0_2, 2);
    gui_element_set_color(temp_s0_3, cheat_menu_row_color(temp_s2));
}
