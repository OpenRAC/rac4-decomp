#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern char mission_banner_screen[];
extern char mission_banner_start[];
extern char mission_banner_destroy[];
extern char mission_banner_slide_in[];

s32 mission_banner_screen_initialized = 0;

/* One-time init: if the flag is clear, call `gui_screen_init` with the four fixed
   pointers (and two nulls) and set the flag; then return the address 0x309878. */
void *mission_banner_get_screen(void) {
    if (mission_banner_screen_initialized == 0) {
        gui_screen_init(mission_banner_screen, mission_banner_start, mission_banner_destroy, mission_banner_slide_in, 0, 0);
        mission_banner_screen_initialized = 1;
    }
    return mission_banner_screen;
}
