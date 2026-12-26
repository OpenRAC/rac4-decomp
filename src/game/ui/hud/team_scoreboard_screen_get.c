#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern char team_scoreboard_screen[];
extern char team_scoreboard_screen_enter[];
extern char team_scoreboard_screen_exit[];
extern char team_scoreboard_update[];

s32 team_scoreboard_screen_initialized = 0;

/* Initialize the referenced object once and return it. */
void *team_scoreboard_screen_get(void) {
    if (team_scoreboard_screen_initialized == 0) {
        gui_screen_init((s32 *)team_scoreboard_screen, (s32)team_scoreboard_screen_enter, (s32)team_scoreboard_screen_exit, (s32)team_scoreboard_update, 0, 0);
        team_scoreboard_screen_initialized = 1;
    }
    return team_scoreboard_screen;
}
