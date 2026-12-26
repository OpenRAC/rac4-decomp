#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Item Item;
typedef struct VTable {
    u8 _p0[0x88];
    void (*set)(Item *, s32);
    s32 (*count)(Item *);
    s32 (*get)(Item *);
    s32 (*mode)(Item *);
    u8 _p98[0x124 - 0x98];
    s32 (*atMin)(Item *);
    s32 (*atMax)(Item *);
} VTable;

struct Item {
    u8 _p0[0x58];
    VTable *vt;
};

typedef struct MpLicenseScreen {
    u8 _p0[0xB8];
    Item *option_list;
    u8 _pBC[0x240 - 0xBC];
    s32 element_id_base;
} MpLicenseScreen;

typedef struct MenuManager {
    u8 _p0[0x118];
    s32 next_screen;
} MenuManager;

typedef struct Net {
    u8 _p0[0x28];
    u8 x28;
} Net;

typedef struct Glob {
    u8 _p0[0x34];
    Net *x34;
} Glob;

extern MenuManager *mp_menu_manager;
extern Glob *mp_session_pal;
extern u8 D_00172300[];

extern void mp_menu_play_sound(s32 id);
extern s32 mp_screen_input_selected_widget(MpLicenseScreen *, s32);
extern void mp_menu_scrollbar_place(s32, s32, s32, s32, s32, s32, s32, s32);

/* Handles input on the option-picking screen: left and right change the value of its list item,
   two buttons switch screens, and the preview prompts are refreshed. Returns 1 when the event is
   used up. */
s32 mp_license_screen_input(MpLicenseScreen *menu, s32 button)
{
    s32 one = 1;
    s32 handled = 0;

    if (mp_screen_input_selected_widget(menu, button) != 0) {
        handled = one;
    }
    if (!handled) {
        if (button == 8) {
            mp_menu_play_sound(0x20);
            mp_session_pal->x34->x28 = one;
            D_00172300[0] = one;
            handled = 1;
            mp_menu_manager->next_screen = 2;
        } else if (button == 6) {
            mp_menu_play_sound(0x1F);
            handled = 1;
            mp_menu_manager->next_screen = 0x1F;
        } else if (button == 1 || button == 0xE) {
            if (menu->option_list->vt->atMin(menu->option_list) != 0) {
                mp_menu_play_sound(4);
            } else {
                mp_menu_play_sound(0x73);
            }
            handled = 1;
            menu->option_list->vt->set(menu->option_list, menu->option_list->vt->get(menu->option_list) - 1);
        } else if (button == 2 || button == 0xF) {
            if (menu->option_list->vt->atMax(menu->option_list) != 0) {
                mp_menu_play_sound(4);
            } else {
                mp_menu_play_sound(0x73);
            }
            handled = 1;
            menu->option_list->vt->set(menu->option_list, menu->option_list->vt->get(menu->option_list) + 1);
        } else {
            if (button == 5) handled = one;
        }
    }
    {
        s32 value = menu->option_list->vt->get(menu->option_list);
        s32 count = menu->option_list->vt->count(menu->option_list);
        s32 mode = menu->option_list->vt->mode(menu->option_list);
        mp_menu_scrollbar_place(value, count, mode, menu->element_id_base | 0x10, menu->element_id_base | 0x11, menu->element_id_base | 0xF,
                          menu->element_id_base | 0xE, menu->element_id_base | 0xC);
    }
    return handled;
}
