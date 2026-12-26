#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern char model_viewer_menu_screen[];
extern char model_viewer_menu_init[];
extern char model_viewer_menu_finish_close[];
extern char model_viewer_menu_update[];

s32 model_viewer_menu_screen_initialized = 0;

/* Initialize the referenced object once and return it. */
void *model_viewer_menu_get_screen(void) {
    if (model_viewer_menu_screen_initialized == 0) {
        gui_screen_init((s32 *)model_viewer_menu_screen, (s32)model_viewer_menu_init, (s32)model_viewer_menu_finish_close, (s32)model_viewer_menu_update, 0, 0);
        model_viewer_menu_screen_initialized = 1;
    }
    return model_viewer_menu_screen;
}
