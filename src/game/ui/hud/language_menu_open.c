#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 text_get(s32);
extern void ui_play_sound(s32 arg0);
extern void ui_list_open(s32 arg0, void (*arg1)());
extern void ui_list_set_geometry(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
extern void ui_list_set_items(s32 arg0, s32 arg1, void *arg2);
extern void ui_list_set_header_image(s32 arg0, s8 arg1);
extern void ui_list_set_selection(s32 arg0, s32 arg1);
extern void language_menu_back();

extern u8 language_setting[];
extern s32 language_menu_entries[];

/* Builds the three-entry menu in the screen, highlighting the entry that matches the current
   setting, and plays sound 0xB. */
void language_menu_open(s32 screen) {
    language_menu_entries[1] = text_get(0x150);
    language_menu_entries[4] = text_get(0x151);
    language_menu_entries[7] = text_get(0x152);
    switch (language_setting[0]) {
    case 4:
        ui_list_set_selection(screen, 2);
        break;
    case 2:
        ui_list_set_selection(screen, 1);
        break;
    default:
        ui_list_set_selection(screen, 0);
        break;
    }
    ui_list_set_geometry(screen, 0.685f, 0.28f, 0.37109375f, 0.048076924f);
    ui_list_set_header_image(screen, 0);
    ui_list_set_items(screen, 3, language_menu_entries);
    ui_list_open(screen, language_menu_back);
    ui_play_sound(0xB);
}
