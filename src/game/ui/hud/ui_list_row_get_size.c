/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct UiList UiList;
struct UiList {
    char _p0[0x34];
    s32 rows;
    char _p38[0x10];
    s32 size_offset;
};

s32 ui_id_offset(s32 *, s32);
s32 gui_element_get_size(s32, f32 *, f32 *);

/* Stores the width and height of a list row's sizing widget, or zeros when the list has no
   sizing offset. */
void ui_list_row_get_size(UiList *list, s32 index, f32 *width, f32 *height) {
    s32 temp_a1;

    temp_a1 = list->size_offset;
    if (temp_a1 > 0) {
        gui_element_get_size(ui_id_offset((s32 *)((index * 0x18) + list->rows + 4), temp_a1), width, height);
        return;
    }
    *width = 0.0f;
    *height = 0.0f;
}
