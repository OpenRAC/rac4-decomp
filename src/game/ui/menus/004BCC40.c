#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct S4BCC40_Elem {
    u8 pad0[0x9];
    u8 unk9;
    u8 unkA;
    u8 padB;
} S4BCC40_Elem;

typedef struct S4BCC40_Row {
    S4BCC40_Elem elems[0x40];
    u8 pad300[0x4];
} S4BCC40_Row;

typedef struct S4BCC40_4 {
    u8 pad0[0x4];
    s32 unk4;
    s32 unk8;
    s32 unkC;
} S4BCC40_4;

typedef struct S4BCC40_A1 {
    u8 pad0[0x4];
    s32 unk4;
    S4BCC40_4 *unk8;
} S4BCC40_A1;

typedef struct S4BCC40_A0 {
    u8 pad0[0x54];
    s32 unk54;
} S4BCC40_A0;

extern s32 challenge_menu_level;
extern S4BCC40_Row level_progress[];

extern s32 ui_id_offset(s32 *, s32);
extern s32 text_get(s32);
extern s32 gui_element_set_text(s32, s32);
extern void gui_element_set_visible(s32, s32);
extern s32 func_0054AB78(s32);
extern s32 func_0054AB08(s32, s32);
extern S4BCC40_4 *func_0054A998(s32);
extern s32 gui_element_set_color(s32, u32);
extern void func_004BCE98(S4BCC40_A1 *, s32, s32);

/* List row callback: shows either the separator text or the challenge name with its medal icons,
   colored brighter when selected. */
void func_004BCC40(S4BCC40_A0 *list, S4BCC40_A1 *row, s32 index) {
    s32 has_medals = 0;
    s32 medal_count = 0;
    S4BCC40_4 *item = row->unk8;

    if (item->unk8 == 1) {
        gui_element_set_text(ui_id_offset(&row->unk4, 9), text_get(item->unkC));
        gui_element_set_visible(ui_id_offset(&row->unk4, 9), 1);
        gui_element_set_visible(ui_id_offset(&row->unk4, 3), 0);
        gui_element_set_visible(ui_id_offset(&row->unk4, 2), 0);
    } else {
        s32 idx;
        S4BCC40_4 *tmp;
        S4BCC40_Elem *elem;

        idx = func_0054AB78(challenge_menu_level);
        tmp = func_0054A998(func_0054AB08(idx, item->unk4));
        gui_element_set_text(ui_id_offset(&row->unk4, 3), text_get(tmp->unk8));
        elem = (S4BCC40_Elem *)((u8 *)level_progress + (item->unk4 * 0xC + ((idx - 1) % 20) * 0x304));
        has_medals = elem->unk9 != 0;
        if (has_medals != 0) {
            medal_count = elem->unkA;
        }
    }

    if (index == list->unk54) {
        gui_element_set_color(ui_id_offset(&row->unk4, 3), 0x80D0D0D0);
    } else {
        gui_element_set_color(ui_id_offset(&row->unk4, 3), 0x80808080);
    }
    func_004BCE98(row, has_medals, medal_count);
}
