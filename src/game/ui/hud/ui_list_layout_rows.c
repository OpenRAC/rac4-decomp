#include "common.h"
#include "names/game.h"

typedef struct UiList { char _p0[0x34]; char *rows; char _p38[0x8]; f32 content_height; char _p44[0xC]; s32 count; s32 f54; s32 flags; f32 f5C; } UiList;
void ui_list_row_get_size(UiList *, s32, f32 *, f32 *);

/* Stacks the rows from the top, storing each row's negated center offset, and totals the content
   height. */
void ui_list_layout_rows(UiList *list) {
    f32 size[2];
    s32 i = 0;
    list->content_height = 0;
    if (list->count != 0) {
        size[1] = list->content_height;
        for (; i < list->count; i++) {
            ui_list_row_get_size(list, i, &size[0], &size[1]);
            *(f32 *)(list->rows + i * 0x18 + 0x10) = -(list->content_height + size[1] * 0.5f);
            list->content_height = list->content_height + size[1];
        }
    }
    list->flags |= 2;
}
