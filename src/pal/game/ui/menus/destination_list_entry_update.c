#include "common.h"
#include "names/pal/game.h"

typedef struct Entry {
    u8 flags[4];
    s32 id;
    s32 custom;
} Entry;

typedef struct Row {
    s32 f0;
    s32 group;
    Entry *entry;
} Row;

typedef struct Level {
    s32 f0;
    s32 name;
} Level;

typedef struct Owner {
    u8 pad0[0x54];
    s32 selected;
} Owner;

extern s32 level_get_challenge_set(s32);
extern void *challenge_set_get(s32);
extern s32 func_004BF098(s32);
extern s32 ui_id_offset(s32 *, s32);
extern const char *text_get(s32);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_color(s32, u32);

/* Sets element 3 text from a table entry name (custom == 0) or func_004BF098, shows
   element 2 when any of the first three flag bytes is set, and colours element 3
   0x80D0D0D0 when index equals owner->selected, else 0x80808080. */
void destination_list_entry_update(Owner *owner, Row *row, s32 index)
{
    Entry *e = row->entry;
    u8 *flags;

    if (e->custom == 0) {
        Level *info = challenge_set_get(level_get_challenge_set(e->id));
        gui_element_set_text(ui_id_offset(&row->group, 3), text_get(info->name));
    } else {
        s32 name = func_004BF098(e->id);
        gui_element_set_text(ui_id_offset(&row->group, 3), text_get(name));
    }
    flags = e->flags;
    if (flags[0] || flags[1] || flags[2]) {
        gui_element_set_visible(ui_id_offset(&row->group, 2), 1);
    } else {
        gui_element_set_visible(ui_id_offset(&row->group, 2), 0);
    }
    if (index == owner->selected) {
        gui_element_set_color(ui_id_offset(&row->group, 3), 0x80D0D0D0);
    } else {
        gui_element_set_color(ui_id_offset(&row->group, 3), 0x80808080);
    }
}
