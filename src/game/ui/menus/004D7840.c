#include "common.h"
#include "names/game.h"

struct Type1 { s32 unk0; s32 unk4; s32 unk8; };
struct Type0 { s32 pad0[2]; struct Type1 *unk8; };
extern s32 ui_id_offset(s32, s32);
extern s32 func_004D8178(s32);
extern s32 func_004D81D8(s32);
extern s32 gui_element_set_text(s32, u32);
extern void gui_element_set_color(s32, s32);

/* Row callback of the leaderboard list: sets the name, the marker text and its color, and the
   amount of the row. */
void func_004D7840(s32 list, struct Type0 *row) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_v0;
    struct Type1 *entry = row->unk8;
    s32 group = (s32)row + 4;
    gui_element_set_text(ui_id_offset(group, 2), entry->unk0);
    temp_s0 = ui_id_offset(group, 3);
    temp_v0 = func_004D81D8(entry->unk8);
    gui_element_set_text(temp_s0, temp_v0);
    gui_element_set_text(ui_id_offset(group, 4), entry->unk4);
    temp_s0_2 = ui_id_offset(group, 3);
    temp_v0 = func_004D8178(entry->unk8);
    gui_element_set_color(temp_s0_2, temp_v0);
}
