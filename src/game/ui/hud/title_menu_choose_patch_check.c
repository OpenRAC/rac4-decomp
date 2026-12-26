#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void ui_menu_push_page(s32 param, s32 count);
extern void ui_boxes_set_count(s32 param, s32 count);
extern void ui_windows_set_count(s32 param, s32 count);

s32 frontend_return_screen = 0;

/* clears a status flag then calls the three setup helpers in order */
void title_menu_choose_patch_check(void) {
    frontend_return_screen = 0;
    ui_menu_push_page(0, 0x22);
    ui_windows_set_count(0, 0);
    ui_boxes_set_count(0, 0);
}
