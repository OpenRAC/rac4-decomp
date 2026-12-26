#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern char hud_popup_shared_screen[];
extern char hud_popup_shared_build_ui[];
extern char hud_popup_shared_release_ui[];
extern char hud_popup_shared_update[];

s32 hud_popup_shared_screen_initialized = 0;

/* Initialize the referenced object once and return it. */
void *hud_popup_shared_screen_get(void) {
    if (hud_popup_shared_screen_initialized == 0) {
        gui_screen_init((s32 *)hud_popup_shared_screen, (s32)hud_popup_shared_build_ui, (s32)hud_popup_shared_release_ui, (s32)hud_popup_shared_update, 0, 0);
        hud_popup_shared_screen_initialized = 1;
    }
    return hud_popup_shared_screen;
}
