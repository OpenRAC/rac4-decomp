#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Sub {
    u8 _p0[0x2E0];
    u8 x2E0;
} Sub;

typedef struct MenuManager {
    u8 _p0[0xE0];
    Sub *xE0;
    u8 _pE4[0x34];
    s32 next_screen;
} MenuManager;

typedef struct WidgetVtable {
    u8 _p0[0x44];
    s32 (*get)(void *);
} WidgetVtable;

typedef struct Widget {
    u8 _p0[0x58];
    WidgetVtable *vt;
} Widget;

typedef struct MpStartMenu {
    u8 _p0[0xB0];
    Widget *items[0x60];
    s32 focused_item;
} MpStartMenu;

extern MenuManager *mp_menu_manager;
extern u8 network_enabled[];
extern u8 mp_start_menu_blank_message_title[];

extern void mp_menu_play_sound(s32 id);
extern void system_restart_in_multiplayer(void);
extern s32 text_get(s32);
extern s32 mp_menu_show_message_box_pal(MenuManager *a0, void *a1, s32 text, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);
extern s32 mp_screen_input_selected_widget(MpStartMenu *);
extern void mp_screen_set_hint(MpStartMenu *, u32);

/* Handles input on the start menu: confirm switches to the screen of the chosen row (the first
   one shows a message instead when a required flag is clear), back leaves the menu. Returns 1
   when the event is used up. */
s32 mp_start_menu_input(MpStartMenu *menu, s32 button)
{
    s32 selected;
    Widget *item;
    MenuManager *context;

    if (button == 5) {
        mp_menu_play_sound(0xE);
        system_restart_in_multiplayer();
        return 1;
    }
    if (button == 7) {
        selected = menu->focused_item;
        if (selected == 1) {
            if (network_enabled[0] != 0) {
                mp_menu_play_sound(0x14);
                mp_menu_manager->next_screen = 0xE;
            } else {
                mp_menu_play_sound(4);
                context = mp_menu_manager;
                mp_menu_show_message_box_pal(context, mp_start_menu_blank_message_title, text_get(0x1A5F), 4, 0.6f, 0, 1, 0);
                mp_menu_play_sound(9);
            }
            return 1;
        }
        if (selected == 2) {
            mp_menu_play_sound(0xF);
            mp_menu_manager->next_screen = 0x17;
            return 1;
        }
        if (selected == 3) {
            mp_menu_play_sound(0x15);
            mp_menu_manager->xE0->x2E0 = 0;
            mp_menu_manager->next_screen = 0x1F;
            return 1;
        }
    }
    if (mp_screen_input_selected_widget(menu) != 0) {
        return 1;
    }
    selected = menu->focused_item;
    if (selected != -1) {
        item = menu->items[selected];
        mp_screen_set_hint(menu, item->vt->get(item));
    } else {
        mp_screen_set_hint(menu, 0xFFFFFFFF);
    }
    return 0;
}
