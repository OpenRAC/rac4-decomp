#include "common.h"
#include "names/game.h"

struct LeaderboardEntry { s32 name; s32 amount; s32 marker_kind; };
struct UiListRow { s32 pad0[2]; struct LeaderboardEntry *entry; };
extern s32 ui_id_offset(s32, s32);
extern s32 leaderboard_marker_color(s32);
extern s32 leaderboard_marker_text(s32);
extern s32 gui_element_set_text(s32, u32);
extern void gui_element_set_color(s32, s32);

/* Row callback of the leaderboard list: sets the name, the marker text and its color, and the
   amount of the row. */
void leaderboard_menu_draw_row(s32 list, struct UiListRow *row) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_v0;
    struct LeaderboardEntry *entry = row->entry;
    s32 group = (s32)row + 4;
    gui_element_set_text(ui_id_offset(group, 2), entry->name);
    temp_s0 = ui_id_offset(group, 3);
    temp_v0 = leaderboard_marker_text(entry->marker_kind);
    gui_element_set_text(temp_s0, temp_v0);
    gui_element_set_text(ui_id_offset(group, 4), entry->amount);
    temp_s0_2 = ui_id_offset(group, 3);
    temp_v0 = leaderboard_marker_color(entry->marker_kind);
    gui_element_set_color(temp_s0_2, temp_v0);
}
