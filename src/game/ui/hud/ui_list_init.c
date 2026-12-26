#include "ui_object.h"
#include "names/game.h"

typedef struct UiListRow UiListRow;
struct UiListRow {
    char _p0[0x8];
    s32 value;
    u8 dirty;
    u8 created;
    char _pE[0xA];
};

typedef struct UiList UiList;
struct UiList {
    char _p0[0x2C];
    s32 id;
    char _p30[0x4];
    UiListRow *rows;
    char _p38[0x4];
    s32 row_type;
    char _p40[0xC];
    s32 capacity;
    s32 count;
    s32 selected;
    s32 flags;
};

void gui_page_add_element(s32);
void ui_anim_init(void *arg0, s32 arg1);
void gui_element_set_shadow(s32, s32);
void gui_element_set_color(s32, s32);
s32 gui_group_append_element(s32, s32);
void gui_group_set_flag(s32, s32, s32);

/* Sets up a scrolling list widget over the given row array: clears every row's state, selects
   nothing and adds the child that serves as the scroll bar. */
void ui_list_init(UiList *list, UiListRow *rows, s32 capacity, s32 row_type) {
    s32 i;

    ui_anim_init(list, 0);
    gui_group_set_flag(list->id, 1, 0);
    gui_container_create(list->id + 2);
    gui_group_set_flag(list->id + 2, 1, 1);
    gui_group_append_element(list->id, list->id + 2);
    list->rows = rows;
    list->row_type = row_type;
    list->selected = -1;
    list->capacity = capacity;
    list->count = 0;
    for (i = 0; i < list->capacity; i++) {
        list->rows[i].created = 0;
        list->rows[i].dirty = 0;
        list->rows[i].value = 0;
    }
    gui_page_add_element(list->id + 1);
    gui_element_set_color(list->id + 1, 0x80202020);
    gui_element_set_shadow(list->id + 1, 1);
    gui_group_append_element(list->id, list->id + 1);
    list->flags |= 3;
}
