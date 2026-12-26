#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern char model_viewer_screen[];
extern char model_viewer_screen_enter_level[];
extern char model_viewer_screen_exit_level[];
extern char model_viewer_screen_update_level[];

s32 model_viewer_screen_initialized_l00 = 0;

/* Initialize the referenced object once and return it. */
void *model_viewer_screen_get_level(void) {
    if (model_viewer_screen_initialized_l00 == 0) {
        gui_screen_init((s32 *)model_viewer_screen, (s32)model_viewer_screen_enter_level, (s32)model_viewer_screen_exit_level, (s32)model_viewer_screen_update_level, 0, 0);
        model_viewer_screen_initialized_l00 = 1;
    }
    return model_viewer_screen;
}
