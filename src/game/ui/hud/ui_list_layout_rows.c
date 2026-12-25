#include "common.h"
#include "names/game.h"

typedef struct UiList_4A15D0 { char _p0[0x34]; char *rows; char _p38[0x8]; f32 content_height; char _p44[0xC]; s32 count; s32 f54; s32 flags; f32 f5C; } UiList_4A15D0;
void func_004A0F98(UiList_4A15D0 *, s32, f32 *, f32 *);

/* Stacks the rows from the top, storing each row's negated center offset, and totals the content
   height. */
void ui_list_layout_rows(UiList_4A15D0 *list) {
    f32 size[2];
    s32 i = 0;
    list->content_height = 0;
    if (list->count != 0) {
        size[1] = list->content_height;
        for (; i < list->count; i++) {
            func_004A0F98(list, i, &size[0], &size[1]);
            *(f32 *)(list->rows + i * 0x18 + 0x10) = -(list->content_height + size[1] * 0.5f);
            list->content_height = list->content_height + size[1];
        }
    }
    list->flags |= 2;
}
