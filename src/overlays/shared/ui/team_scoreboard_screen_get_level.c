#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern char team_scoreboard_screen[];
extern char team_scoreboard_screen_enter_level[];
extern char team_scoreboard_screen_exit_level[];
extern char team_scoreboard_screen_update_level[];

s32 D_002227A4 = 0;

/* Initialize the referenced object once and return it. */
void *team_scoreboard_screen_get_level(void) {
    if (D_002227A4 == 0) {
        gui_screen_init((s32 *)team_scoreboard_screen, (s32)team_scoreboard_screen_enter_level, (s32)team_scoreboard_screen_exit_level, (s32)team_scoreboard_screen_update_level, 0, 0);
        D_002227A4 = 1;
    }
    return team_scoreboard_screen;
}
