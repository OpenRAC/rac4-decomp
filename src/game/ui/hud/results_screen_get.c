#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern char results_screen[];
extern char results_screen_enter[];
extern char results_screen_exit[];
extern char results_screen_update[];

s32 results_screen_initialized = 0;

/* Initialize the referenced object once and return it. */
void *results_screen_get(void) {
    if (results_screen_initialized == 0) {
        gui_screen_init((s32 *)results_screen, (s32)results_screen_enter, (s32)results_screen_exit, (s32)results_screen_update, 0, 0);
        results_screen_initialized = 1;
    }
    return results_screen;
}
