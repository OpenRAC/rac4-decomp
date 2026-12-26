#include "common.h"
#include "names/game.h"

typedef struct ResultsEntry {
    s32 label;
    s32 value;
} ResultsEntry;

typedef struct UiList {
    char _p0[0x54];
    s32 selected_index;
} UiList;

typedef struct UiListRow {
    s32 f0;
    s32 widget_group;
    ResultsEntry *entry;
} UiListRow;

extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_color(s32, s32);

/* Row callback of the results list: sets the label and value of the row and highlights it when
   selected. */
void results_menu_draw_row(UiList *list, UiListRow *row, s32 index) {
    s32 *group;
    ResultsEntry *entry;

    group = &row->widget_group;
    entry = row->entry;
    gui_element_set_text(ui_id_offset(group, 2), entry->label);
    gui_element_set_text(ui_id_offset(group, 3), entry->value);
    if (index == list->selected_index) {
        gui_element_set_color(ui_id_offset(group, 2), 0x80D0D0D0);
        gui_element_set_color(ui_id_offset(group, 3), 0x80D0D0D0);
        return;
    }
    gui_element_set_color(ui_id_offset(group, 2), 0x80808080);
    gui_element_set_color(ui_id_offset(group, 3), 0x80808080);
}
