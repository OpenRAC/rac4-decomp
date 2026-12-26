#include "common.h"
#include "names/levels.h"

extern s32 mp_screen_set_selection(void *arg0, s32 arg1, s32 arg2);
extern void mp_menu_play_sound(s32 arg0);

typedef struct ListWidgetVtable {
    u8 p0[0x20];
    void (*set_state)(void *, s32, s32);
    u8 p24[0x70];
    s32 (*get_count)(void *);
    u8 p98[0xC];
    void (*set_selected)(void *, s32);
    s32 (*get_selected)(void *);
} ListWidgetVtable;

typedef struct MenuWidget {
    u8 p0[0x58];
    ListWidgetVtable *vt;
} MenuWidget;

typedef struct MainMenuScreen {
    u8 p0[0xB0];
    MenuWidget *slots[0x60];
    s32 selected_item;
    u8 p234[0x3C];
    s32 previous_selection;
    u8 p274[0x470];
    s32 buddy_count;
} MainMenuScreen;

/* Handles focus input for the buddy list in slot 12 of the main menu: inputs 3 and 4 move the
   focus to or from the list, and inputs 1 and 2 wrap the cursor at either end. Returns 1 when it
   consumed the input. */
s32 mp_main_menu_buddy_list_input(MainMenuScreen *screen, s32 input) {
    MenuWidget *item;
    MenuWidget **slots;
    MenuWidget **p;
    s32 temp;

    if ((u32)(input - 3) < 2) {
        if (screen->selected_item == 0xC) {
            mp_menu_play_sound(0x77);
            mp_screen_set_selection(screen, screen->previous_selection, 0);
            item = screen->slots[12];
            item->vt->set_state(item, 2, 0);
            return 1;
        }
        if (screen->buddy_count > 0) {
            mp_menu_play_sound(0x76);
            item = screen->slots[12];
            item->vt->set_state(item, 4, 0);
            mp_screen_set_selection(screen, 0xC, 0);
            return 1;
        }
    }
    if (screen->selected_item != 0xC) {
        return 0;
    }
    if (input == 1) {
        item = screen->slots[12];
        slots = screen->slots;
        if (item->vt->get_selected(item) == 0) {
            mp_menu_play_sound(0x79);
            p = &slots[screen->selected_item];
            item = *p;
            item->vt->set_selected(item, screen->buddy_count - 1);
            return 1;
        }
    }
    if (input == 2) {
        item = screen->slots[screen->selected_item];
        temp = item->vt->get_selected(item);
        item = screen->slots[screen->selected_item];
        if (temp != item->vt->get_count(item) - 1) {
            return 0;
        }
        mp_menu_play_sound(0x79);
        item = screen->slots[screen->selected_item];
        item->vt->set_selected(item, 0);
        return 1;
    }
    return 0;
}
