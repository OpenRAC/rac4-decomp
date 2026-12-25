#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type1 {
    int f0;
    char p[8];
} Type1;
typedef struct Type2 {
    char p[12];
    int fC;
    int f10;
    void (*f14)(int);
} Type2;
extern Type1 D_003D1B00[];
extern Type2 team_scoreboard_state[];
extern int D_00221718;
s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_visible(s32, s32);
/* Refresh the ten availability indicators and invoke the completion callback. */
void func_004B0970(void)
{
    int i;
    Type1 *p = D_003D1B00;
    for (i = 0; i < 10; i++, p++)
        gui_element_set_visible(ui_id_offset(&D_00221718, p->f0), i < team_scoreboard_state[0].fC);
    team_scoreboard_state[0].f14(0);
}
