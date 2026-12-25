#include "common.h"
#include "names/game.h"

extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 func_004BF098(s32 arg0);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern void *func_0054A980(s32 arg0);
extern s32 func_0054AAD8(s32 arg0);

typedef struct {
    u8 f0[4];
    s32 f4;
    s32 f8;
} TypeItem;

typedef struct {
    s32 f0;
    s32 f4;
    TypeItem *f8;
} TypeEntry;

typedef struct {
    u8 f0[0x54];
    s32 selected;
} TypeList;

// Update widget label, icon visibility, and text color for a list entry.
void func_004C10F0(TypeList *list, TypeEntry *entry, s32 index) {
    TypeItem *item;

    item = entry->f8;
    if (item->f8 == 0) {
        s32 *info = (s32 *)func_0054A980(func_0054AAD8(item->f4));
        gui_element_set_text(ui_id_offset(&entry->f4, 3), text_get(info[1]));
    } else {
        s32 id = func_004BF098(item->f4);
        gui_element_set_text(ui_id_offset(&entry->f4, 3), text_get(id));
    }
    if (item->f0[0] != 0) {
        goto show;
    }
    if (item->f0[1] != 0) {
        goto show;
    }
    if (item->f0[2] != 0) {
show:
        gui_element_set_visible(ui_id_offset(&entry->f4, 2), 1);
    } else {
        gui_element_set_visible(ui_id_offset(&entry->f4, 2), 0);
    }
    if (index == list->selected) {
        gui_element_set_color(ui_id_offset(&entry->f4, 3), 0x80D0D0D0);
    } else {
        gui_element_set_color(ui_id_offset(&entry->f4, 3), 0x80808080);
    }
}
