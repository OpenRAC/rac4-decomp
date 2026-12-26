#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 unknown0[12];
    u8 dirty;
    u8 unknownD[11];
} Row;

typedef s32 (*Validator)(s32);

typedef struct {
    u8 unknown0[0x34];
    Row *rows;
    u8 unknown38[12];
    Validator validate;
    u8 unknown48[8];
    s32 count;
    s32 selected;
    u32 flags;
} List;

extern void ui_list_select_next(List *);

/* Selects a row, clamped to the row count, marking the old and new rows for redraw, then
   validates the selection. */
void ui_list_set_selected(List *list, s32 index)
{
    s32 last;

    if (list->count != 0) {
        last = list->count - 1;
        index = index > last ? last : index;
        index = index < 0 ? 0 : index;
        if (index != list->selected) {
            if (list->selected >= 0) {
                list->rows[list->selected].dirty = 1;
            }
            list->selected = index;
            if (index >= 0) {
                list->rows[index].dirty = 1;
            }
            list->flags |= 2;
        }
        if (list->selected >= 0 && list->validate != 0 &&
            list->validate(list->selected) == 0) {
            ui_list_select_next(list);
        }
    }
}
