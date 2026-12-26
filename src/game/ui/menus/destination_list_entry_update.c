#include "common.h"
#include "names/game.h"

extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 cup_get_name_text(s32 arg0);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern void *challenge_set_get(s32 arg0);
extern s32 level_get_challenge_set(s32 arg0);

typedef struct {
    u8 progress_flags[4];
    s32 target_id;
    s32 is_cup;
} StarMapEntry;

typedef struct {
    s32 f0;
    s32 element;
    StarMapEntry *data;
} UiListRow;

typedef struct {
    u8 f0[0x54];
    s32 selected;
} UiList;

// Update widget label, icon visibility, and text color for a list entry.
void destination_list_entry_update(UiList *list, UiListRow *entry, s32 index) {
    StarMapEntry *item;

    item = entry->data;
    if (item->is_cup == 0) {
        s32 *info = (s32 *)challenge_set_get(level_get_challenge_set(item->target_id));
        gui_element_set_text(ui_id_offset(&entry->element, 3), text_get(info[1]));
    } else {
        s32 id = cup_get_name_text(item->target_id);
        gui_element_set_text(ui_id_offset(&entry->element, 3), text_get(id));
    }
    if (item->progress_flags[0] != 0) {
        goto show;
    }
    if (item->progress_flags[1] != 0) {
        goto show;
    }
    if (item->progress_flags[2] != 0) {
show:
        gui_element_set_visible(ui_id_offset(&entry->element, 2), 1);
    } else {
        gui_element_set_visible(ui_id_offset(&entry->element, 2), 0);
    }
    if (index == list->selected) {
        gui_element_set_color(ui_id_offset(&entry->element, 3), 0x80D0D0D0);
    } else {
        gui_element_set_color(ui_id_offset(&entry->element, 3), 0x80808080);
    }
}
