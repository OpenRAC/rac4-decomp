#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern char ui_shared_widgets_screen[];
extern char ui_shared_widgets_create[];
extern char ui_shared_widgets_screen_exit[];
extern char ui_shared_widgets_update[];

s32 ui_shared_widgets_screen_initialized = 0;

/* Initialize the referenced object once and return it. */
void *ui_shared_widgets_screen_get(void) {
    if (ui_shared_widgets_screen_initialized == 0) {
        gui_screen_init((s32 *)ui_shared_widgets_screen, (s32)ui_shared_widgets_create, (s32)ui_shared_widgets_screen_exit, (s32)ui_shared_widgets_update, 0, 0);
        ui_shared_widgets_screen_initialized = 1;
    }
    return ui_shared_widgets_screen;
}
