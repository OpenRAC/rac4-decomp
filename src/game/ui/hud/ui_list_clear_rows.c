#include "common.h"
#include "names/game.h"

extern void gui_element_set_visible(s32, s32);

typedef struct {
    s32 f0;
    s32 element;
    u8 pad8[5];
    u8 created;
    u8 padE[10];
} UiListRow;

typedef struct {
    u8 pad0[0x34];
    UiListRow *rows;
    u8 pad38[0x18];
    s32 row_count;
    s32 selected_row;
} UiList;

/* Calls `gui_element_set_visible` on the second word of each flagged 0x18-byte entry, then clears the count and sets the next word to -1. */
void ui_list_clear_rows(UiList *arg0) {
    s32 i;

    for (i = 0; i < arg0->row_count; i++) {
        if (arg0->rows[i].created != 0) {
            gui_element_set_visible(arg0->rows[i].element, 0);
        }
    }
    arg0->row_count = 0;
    arg0->selected_row = -1;
}
