#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 team_scoreboard_widgets;
extern s32 team_scoreboard_team_elements[];
extern void (*team_scoreboard_layout_handler[])(int);
extern char team_scoreboard_team_texts[];
extern s32 ui_player_get_layout(u32 index);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_layout_instantiate(s32 *group, s32 type, s32 owner);
extern s32 gui_element_set_shadow(u32 id, s32 enabled);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_set_page_root(s32 index, s32 handle);
extern void team_scoreboard_layout(int);
extern void team_scoreboard_space_marks(int);

/* Creates the team scoreboard layout, choosing the variant and resize function by screen layout,
   and attaches its texts. */
void team_scoreboard_create(void)
{
    s32 i;

    switch (ui_player_get_layout(0)) {
    case 0:
    case 2:
        gui_layout_instantiate(&team_scoreboard_widgets, 0x13, -1);
        team_scoreboard_layout_handler[0] = team_scoreboard_layout;
        break;
    case 1:
    case 3:
    case 4:
        gui_layout_instantiate(&team_scoreboard_widgets, 0x14, -1);
        team_scoreboard_layout_handler[0] = team_scoreboard_space_marks;
        break;
    }
    for (i = 0; i < 3; i++) {
        gui_element_set_shadow(ui_id_offset(&team_scoreboard_widgets, team_scoreboard_team_elements[i + 4]), 1);
        gui_element_set_shadow(ui_id_offset(&team_scoreboard_widgets, team_scoreboard_team_elements[i + 11]), 1);
    }
    gui_set_page_root(5, team_scoreboard_widgets);
    gui_element_set_text(ui_id_offset(&team_scoreboard_widgets, team_scoreboard_team_elements[2]), team_scoreboard_team_texts);
    gui_element_set_text(ui_id_offset(&team_scoreboard_widgets, team_scoreboard_team_elements[3]), team_scoreboard_team_texts + 8);
    gui_element_set_text(ui_id_offset(&team_scoreboard_widgets, team_scoreboard_team_elements[9]), team_scoreboard_team_texts + 0x34);
    gui_element_set_text(ui_id_offset(&team_scoreboard_widgets, team_scoreboard_team_elements[10]), team_scoreboard_team_texts + 0x3C);
}
