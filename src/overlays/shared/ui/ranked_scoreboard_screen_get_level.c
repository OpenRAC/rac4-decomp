#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern char ranked_scoreboard_screen[];
extern char ranked_scoreboard_screen_enter_level[];
extern char ranked_scoreboard_screen_exit_level[];
extern char ranked_scoreboard_screen_update_level[];

s32 D_002227B4 = 0;

/* Initialize the referenced object once and return it. */
void *ranked_scoreboard_screen_get_level(void) {
    if (D_002227B4 == 0) {
        gui_screen_init((s32 *)ranked_scoreboard_screen, (s32)ranked_scoreboard_screen_enter_level, (s32)ranked_scoreboard_screen_exit_level, (s32)ranked_scoreboard_screen_update_level, 0, 0);
        D_002227B4 = 1;
    }
    return ranked_scoreboard_screen;
}
