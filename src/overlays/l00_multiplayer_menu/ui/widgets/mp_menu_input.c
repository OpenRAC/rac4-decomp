#include "common.h"
#include "names/levels.h"

typedef struct Entry Entry;

typedef struct {
    u8 pad00[0x18];
    void (*handle_input)(Entry *, s32);
    u8 pad1C[4];
    void (*f20)(Entry *, s32, s32);
} MenuEntryMethods;

struct Entry {
    u8 pad00[4];
    s32 type;
    u8 pad08[0x50];
    MenuEntryMethods *methods;
};

typedef struct {
    u8 pad00[0x5C];
    s32 page;
    u8 pad60[0xC0];
    s32 count;
    Entry *entries[256];
    s32 selection;
    s32 previous;
    s32 scroll;
    u8 active;
    u8 mode;
} Menu;

extern void mp_menu_play_sound(s32 action);
extern void mp_menu_clamp_selection(Menu *menu);

/* Updates the entries, then moves the list selection for a menu input; returns 1 when the input was used. */
s32 mp_menu_input(Menu *menu, s32 input)
{
    s32 i;
    s32 index;

    for (i = 0; i < menu->count; i++) {
        if (menu->entries[i]->type != 3) {
            menu->entries[i]->methods->f20(menu->entries[i], 0, 0);
        }
    }
    menu->previous = menu->selection;
    if (menu->mode == 1) {
        menu->active = 1;
        if (input == 1) {
            index = menu->selection - 1;
            while (index >= 0 && menu->entries[index]->type == 3) {
                index--;
            }
            if (index >= 0) {
                menu->selection = index;
                mp_menu_play_sound(0);
                mp_menu_clamp_selection(menu);
                return 1;
            }
            menu->scroll = 0;
        } else if (input == 2) {
            for (index = menu->selection + 1; index < menu->count; index++) {
                if (menu->entries[index]->type != 3) {
                    break;
                }
            }
            if (index < menu->count) {
                menu->selection = index;
                mp_menu_play_sound(0);
                mp_menu_clamp_selection(menu);
                return 1;
            }
            menu->scroll = menu->count - menu->page;
        } else if (input == 11) {
            menu->selection = menu->selection - (menu->page - 1);
            if (menu->selection < 0) {
                mp_menu_play_sound(0);
                menu->selection = 0;
            }
            mp_menu_clamp_selection(menu);
            return 1;
        } else if (input == 12) {
            menu->selection = menu->selection + (menu->page - 1);
            if (menu->selection > menu->count - 1) {
                mp_menu_play_sound(0);
                menu->selection = menu->count - 1;
            }
            mp_menu_clamp_selection(menu);
            return 1;
        }
    } else if (menu->active == 0) {
        if (input == 7) {
            mp_menu_play_sound(0);
            menu->active = 1;
            mp_menu_clamp_selection(menu);
            return 1;
        }
    } else if (input == 7) {
        menu->active = 0;
    } else if (input == 1) {
        if (menu->selection > 0) {
            mp_menu_play_sound(0);
            menu->selection--;
        }
        mp_menu_clamp_selection(menu);
        return 1;
    } else if (input == 2) {
        if (menu->selection < menu->count - 1) {
            mp_menu_play_sound(0);
            menu->selection++;
        }
        mp_menu_clamp_selection(menu);
        return 1;
    } else if (input == 11) {
        menu->selection = menu->selection - (menu->page - 1);
        if (menu->selection < 0) {
            mp_menu_play_sound(0);
            menu->selection = 0;
        }
        mp_menu_clamp_selection(menu);
        return 1;
    } else if (input == 12) {
        menu->selection = menu->selection + (menu->page - 1);
        if (menu->selection > menu->count - 1) {
            mp_menu_play_sound(0);
            menu->selection = menu->count - 1;
        }
        mp_menu_clamp_selection(menu);
        return 1;
    } else if (input == 5) {
        menu->active = 0;
        mp_menu_clamp_selection(menu);
        return 1;
    }
    if (menu->selection >= 0) {
        menu->entries[menu->selection]->methods->handle_input(menu->entries[menu->selection], input);
    }
    mp_menu_clamp_selection(menu);
    return 0;
}
