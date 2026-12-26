#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern char meter_overlay_screen[];
extern char meter_overlay_start[];
extern char meter_overlay_screen_exit[];
extern char meter_overlay_update[];

s32 meter_overlay_screen_initialized = 0;

/* Initialize the referenced object once and return it. */
void *meter_overlay_screen_get(void) {
    if (meter_overlay_screen_initialized == 0) {
        gui_screen_init((s32 *)meter_overlay_screen, (s32)meter_overlay_start, (s32)meter_overlay_screen_exit, (s32)meter_overlay_update, 0, 0);
        meter_overlay_screen_initialized = 1;
    }
    return meter_overlay_screen;
}
