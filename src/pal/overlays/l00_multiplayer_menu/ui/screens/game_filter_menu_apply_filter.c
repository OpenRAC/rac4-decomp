#include "common.h"
#include "names/pal/levels.h"

extern void mp_game_setting_override_remove(s32 arg0, s32 arg1);
extern s32 mp_game_setting_override_add(void *, s32, s32, s32);
extern s16 mp_map_level_by_index_ntsc(int arg0);

typedef struct Widget Widget;
typedef struct {
    u8 pad0[0xA8];
    s32 (*selection)(Widget *);
    u8 padAC[0x2C];
    s32 (*value)(Widget *);
} WidgetMethods;

struct Widget {
    u8 pad0[0x58];
    WidgetMethods *methods;
};

typedef struct {
    u8 pad0[0xC0];
    Widget *xC0, *xC4, *xC8, *xCC, *xD0;
    u8 padD4[0x260 - 0xD4];
    u8 settings[1];
} GameFilterMenu;

/* Reads the five option widgets and writes their choices into the filter at +0x260; choice 0
   clears the entry. Probably the game search filter screen. */
void game_filter_menu_apply_filter(GameFilterMenu *menu)
{
    u8 *filter;
    s32 choice;

    if (menu->xC0->methods->selection(menu->xC0) == 0) {
        mp_game_setting_override_remove((s32)menu->settings, 5);
    } else if (menu->xC0->methods->selection(menu->xC0) == 1) {
        mp_game_setting_override_add(menu->settings, 5, 2, 0);
    } else if (menu->xC0->methods->selection(menu->xC0) == 2) {
        mp_game_setting_override_add(menu->settings, 5, 2, 3);
    } else if (menu->xC0->methods->selection(menu->xC0) == 3) {
        mp_game_setting_override_add(menu->settings, 5, 2, 4);
    } else if (menu->xC0->methods->selection(menu->xC0) == 4) {
        mp_game_setting_override_add(menu->settings, 5, 2, 1);
    } else if (menu->xC0->methods->selection(menu->xC0) == 5) {
        mp_game_setting_override_add(menu->settings, 5, 2, 2);
    }
    filter = menu->settings;

    choice = menu->xC4->methods->selection(menu->xC4);
    if (choice == 0) {
        mp_game_setting_override_remove((s32)filter, 3);
    } else {
        mp_game_setting_override_add(filter, 3, 2, mp_map_level_by_index_ntsc(choice - 1));
    }

    if (menu->xC8->methods->selection(menu->xC8) == 0) {
        mp_game_setting_override_remove((s32)filter, 0x2A);
    } else if (menu->xC8->methods->selection(menu->xC8) == 1) {
        mp_game_setting_override_add(filter, 0x2A, 2, 0);
    } else if (menu->xC8->methods->selection(menu->xC8) == 2) {
        mp_game_setting_override_add(filter, 0x2A, 2, 1);
    }

    choice = menu->xCC->methods->value(menu->xCC);
    if (choice == 0) {
        mp_game_setting_override_remove((s32)filter, 4);
    } else {
        mp_game_setting_override_add(filter, 4, 1, choice);
    }
    mp_game_setting_override_add(filter, 0x3A, 2, 0);
    mp_game_setting_override_add(filter, 0x44, 2, menu->xD0->methods->selection(menu->xD0));
    mp_game_setting_override_add(filter, 0, 4, 0);
}
