#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type1 {
    int f0;
    char p[16];
} Type1;
typedef struct Type2 {
    char p[4];
    int f4;
    int f8;
    void (*fC)(int);
} Type2;
extern Type1 ranked_scoreboard_row_widgets[];
extern Type2 ranked_scoreboard_state[];
extern int ranked_scoreboard_widgets;
s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_visible(s32, s32);
/* Refresh four availability indicators and invoke the completion callback. */
void ranked_scoreboard_show_rows(void)
{
    int i;
    Type1 *p = ranked_scoreboard_row_widgets;
    for (i = 0; i < 4; i++, p++)
        gui_element_set_visible(ui_id_offset(&ranked_scoreboard_widgets, p->f0), i < ranked_scoreboard_state[0].f4);
    ranked_scoreboard_state[0].fC(0);
}
