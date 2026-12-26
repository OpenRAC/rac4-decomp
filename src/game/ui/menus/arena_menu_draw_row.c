#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct ChallengeProgress {
    u8 pad0[0x9];
    u8 completed;
    u8 medal_count;
    u8 padB;
} ChallengeProgress;

typedef struct S4BCC40_Row {
    ChallengeProgress elems[0x40];
    u8 pad300[0x4];
} S4BCC40_Row;

typedef struct ArenaListItem {
    u8 pad0[0x4];
    s32 challenge_index;
    s32 is_separator;
    s32 name_text_id;
} ArenaListItem;

typedef struct ListRow {
    u8 pad0[0x4];
    s32 element_root;
    ArenaListItem *item;
} ListRow;

typedef struct ScrollList {
    u8 pad0[0x54];
    s32 selected;
} ScrollList;

extern s32 challenge_menu_level;
extern S4BCC40_Row level_progress[];

extern s32 ui_id_offset(s32 *, s32);
extern s32 text_get(s32);
extern s32 gui_element_set_text(s32, s32);
extern void gui_element_set_visible(s32, s32);
extern s32 challenge_set_level_get(s32);
extern s32 challenge_id_get(s32, s32);
extern ArenaListItem *challenge_def_get(s32);
extern s32 gui_element_set_color(s32, u32);
extern void arena_menu_set_medal_icons(ListRow *, s32, s32);

/* List row callback: shows either the separator text or the challenge name with its medal icons,
   colored brighter when selected. */
void arena_menu_draw_row(ScrollList *list, ListRow *row, s32 index) {
    s32 has_medals = 0;
    s32 medal_count = 0;
    ArenaListItem *item = row->item;

    if (item->is_separator == 1) {
        gui_element_set_text(ui_id_offset(&row->element_root, 9), text_get(item->name_text_id));
        gui_element_set_visible(ui_id_offset(&row->element_root, 9), 1);
        gui_element_set_visible(ui_id_offset(&row->element_root, 3), 0);
        gui_element_set_visible(ui_id_offset(&row->element_root, 2), 0);
    } else {
        s32 idx;
        ArenaListItem *tmp;
        ChallengeProgress *elem;

        idx = challenge_set_level_get(challenge_menu_level);
        tmp = challenge_def_get(challenge_id_get(idx, item->challenge_index));
        gui_element_set_text(ui_id_offset(&row->element_root, 3), text_get(tmp->is_separator));
        elem = (ChallengeProgress *)((u8 *)level_progress + (item->challenge_index * 0xC + ((idx - 1) % 20) * 0x304));
        has_medals = elem->completed != 0;
        if (has_medals != 0) {
            medal_count = elem->medal_count;
        }
    }

    if (index == list->selected) {
        gui_element_set_color(ui_id_offset(&row->element_root, 3), 0x80D0D0D0);
    } else {
        gui_element_set_color(ui_id_offset(&row->element_root, 3), 0x80808080);
    }
    arena_menu_set_medal_icons(row, has_medals, medal_count);
}
