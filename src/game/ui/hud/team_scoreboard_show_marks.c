#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type1 {
    int element_id;
    char p[8];
} Type1;
typedef struct TeamScoreboardState {
    char p[12];
    int shown_count;
    int f10;
    void (*f14)(int);
} TeamScoreboardState;
extern Type1 team_scoreboard_mark_elements[];
extern TeamScoreboardState team_scoreboard_state[];
extern int team_scoreboard_widgets;
s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_visible(s32, s32);
/* Refresh the ten availability indicators and invoke the completion callback. */
void team_scoreboard_show_marks(void)
{
    int i;
    Type1 *p = team_scoreboard_mark_elements;
    for (i = 0; i < 10; i++, p++)
        gui_element_set_visible(ui_id_offset(&team_scoreboard_widgets, p->element_id), i < team_scoreboard_state[0].shown_count);
    team_scoreboard_state[0].f14(0);
}
