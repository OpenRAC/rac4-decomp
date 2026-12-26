#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern char ranked_scoreboard_screen[];
extern char ranked_scoreboard_screen_enter[];
extern char ranked_scoreboard_screen_exit[];
extern char ranked_scoreboard_update[];

s32 ranked_scoreboard_screen_initialized = 0;

/* Initialize the referenced object once and return it. */
void *ranked_scoreboard_screen_get(void) {
    if (ranked_scoreboard_screen_initialized == 0) {
        gui_screen_init((s32 *)ranked_scoreboard_screen, (s32)ranked_scoreboard_screen_enter, (s32)ranked_scoreboard_screen_exit, (s32)ranked_scoreboard_update, 0, 0);
        ranked_scoreboard_screen_initialized = 1;
    }
    return ranked_scoreboard_screen;
}
