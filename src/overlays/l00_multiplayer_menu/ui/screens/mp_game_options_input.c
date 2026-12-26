/* cflags: -fno-gcse */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Widget Widget;
typedef struct WidgetVtable {
    u8 pad0[0x20];
    void (*set_state)(Widget *, s32, s32);
    void (*x24)(Widget *, s32, s32);
    u8 pad28[0x44 - 0x28];
    s32 (*get_hint)(Widget *);
    u8 pad48[0x8C - 0x48];
    s32 (*x8C)(Widget *);
    s32 (*x90)(Widget *);
    s32 (*x94)(Widget *);
    u8 pad98[0xA4 - 0x98];
    void (*xA4)(Widget *, s32);
    s32 (*get_selected_index)(Widget *);
    u8 padAC[0xC0 - 0xAC];
    s32 (*xC0)(Widget *);
    u8 padC4[0xD4 - 0xC4];
    void (*xD4)(Widget *, s32);
    s32 (*xD8)(Widget *);
    s32 (*xDC)(Widget *);
} WidgetVtable;

struct Widget {
    u8 pad0[4];
    s32 x4;
    u8 pad8[0x58 - 8];
    WidgetVtable *vt;
};

typedef struct MpGameOptions {
    u8 pad0[0xB0];
    Widget *w[(0x230 - 0xB0) / 4];
    s32 focused_item;
    u8 pad234[0x240 - 0x234];
    s32 element_id_base;
    u8 pad244[0x2A0 - 0x244];
    u8 toggle_flags[0x14];
    u8 team_flags[4];
    u8 x2B8;
} MpGameOptions;

typedef struct MenuManager {
    u8 pad0[0x118];
    s32 next_screen;
} MenuManager;

extern s32 mp_menu_manager;

extern s32 mp_screen_input_selected_widget(MpGameOptions *, s32);
extern void mp_screen_set_hint(MpGameOptions *, u32);
extern void mp_menu_play_sound(s32);
extern s32 mp_map_index_by_level(s32);
extern void mp_menu_scrollbar_place(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 *func_L00_00764E48(s32);
extern void mp_menu_show_four_toggle_screen(s32, s32 *, s32);
extern void mp_menu_show_eight_toggle_screen(s32, void *, s32);
extern void mp_game_options_set_rows(MpGameOptions *);
extern void mp_game_options_update_map_preview(MpGameOptions *);
extern void mp_game_options_update_option_state(MpGameOptions *);
extern void mp_game_options_apply(MpGameOptions *);

/* Handles input on the game rules screen: keeps the preview and rows in step with the chosen
   mode and map, edits the weapon and team flags, and on confirm or back applies or drops the
   settings. Returns 1 when the event is used up. */
s32 mp_game_options_input(MpGameOptions *menu, s32 button)
{
    s32 handled = 0;
    MenuManager *context = (MenuManager *)mp_menu_manager;
    s32 a, b, c, t;
    Widget *preview;
    s32 delay;

    a = menu->w[(0x130 - 0xB0) / 4]->vt->x90(menu->w[(0x130 - 0xB0) / 4]);
    b = menu->w[(0x130 - 0xB0) / 4]->vt->x8C(menu->w[(0x130 - 0xB0) / 4]);
    c = menu->w[(0x130 - 0xB0) / 4]->vt->x94(menu->w[(0x130 - 0xB0) / 4]);
    t = menu->element_id_base;
    mp_menu_scrollbar_place(a, b, c, t | 0x18, t | 0x19, t | 0x17, t | 0x16, t | 0x14);

    if (menu->w[(0xC8 - 0xB0) / 4]->vt->get_selected_index(menu->w[(0xC8 - 0xB0) / 4]) == 0) {
        menu->w[(0x138 - 0xB0) / 4]->vt->set_state(menu->w[(0x138 - 0xB0) / 4], 3, 0);
    } else {
        menu->w[(0x138 - 0xB0) / 4]->vt->set_state(menu->w[(0x138 - 0xB0) / 4], 4, 0);
    }
    if (menu->w[(0xC8 - 0xB0) / 4]->x4 != 3) {
        menu->x2B8 = menu->w[(0xC8 - 0xB0) / 4]->vt->get_selected_index(menu->w[(0xC8 - 0xB0) / 4]) != 0;
    }
    if (menu->w[(0xBC - 0xB0) / 4]->vt->get_selected_index(menu->w[(0xBC - 0xB0) / 4]) == mp_map_index_by_level(0x29) ||
        menu->w[(0xBC - 0xB0) / 4]->vt->get_selected_index(menu->w[(0xBC - 0xB0) / 4]) == mp_map_index_by_level(0x30)) {
        if (menu->focused_item == 6) {
            if (button == 7 || button == 3 || button == 4) {
                handled = 1;
            }
        }
    }

    if (menu->w[(0xB8 - 0xB0) / 4]->vt->get_selected_index(menu->w[(0xB8 - 0xB0) / 4]) == 0) {
        if (menu->w[(0xF0 - 0xB0) / 4]->vt->get_selected_index(menu->w[(0xF0 - 0xB0) / 4]) == 1) {
            menu->w[(0xE0 - 0xB0) / 4]->vt->x24(menu->w[(0xE0 - 0xB0) / 4], 3, 0);
            menu->w[(0xDC - 0xB0) / 4]->vt->x24(menu->w[(0xDC - 0xB0) / 4], 0, 0);
            menu->w[(0xE4 - 0xB0) / 4]->vt->x24(menu->w[(0xE4 - 0xB0) / 4], 0, 0);
        } else if (menu->w[(0xF0 - 0xB0) / 4]->vt->get_selected_index(menu->w[(0xF0 - 0xB0) / 4]) == 2) {
            menu->w[(0xE0 - 0xB0) / 4]->vt->x24(menu->w[(0xE0 - 0xB0) / 4], 3, 0);
            menu->w[(0xDC - 0xB0) / 4]->vt->x24(menu->w[(0xDC - 0xB0) / 4], 3, 0);
            menu->w[(0xE4 - 0xB0) / 4]->vt->x24(menu->w[(0xE4 - 0xB0) / 4], 3, 0);
        } else {
            menu->w[(0xE0 - 0xB0) / 4]->vt->x24(menu->w[(0xE0 - 0xB0) / 4], 0, 0);
            menu->w[(0xDC - 0xB0) / 4]->vt->x24(menu->w[(0xDC - 0xB0) / 4], 0, 0);
            menu->w[(0xE4 - 0xB0) / 4]->vt->x24(menu->w[(0xE4 - 0xB0) / 4], 0, 0);
        }
    }

    if (handled == 0) {
        handled = mp_screen_input_selected_widget(menu, button);
    }

    preview = NULL;
    delay = 0;
    if (menu->w[(0xB8 - 0xB0) / 4]->vt->get_selected_index(menu->w[(0xB8 - 0xB0) / 4]) == 0) {
        preview = menu->w[(0xE0 - 0xB0) / 4];
        delay = 0x46;
    } else if (menu->w[(0xB8 - 0xB0) / 4]->vt->get_selected_index(menu->w[(0xB8 - 0xB0) / 4]) == 1) {
        preview = menu->w[(0x110 - 0xB0) / 4];
        delay = 0x3C;
    } else if (menu->w[(0xB8 - 0xB0) / 4]->vt->get_selected_index(menu->w[(0xB8 - 0xB0) / 4]) == 2) {
        preview = menu->w[(0x124 - 0xB0) / 4];
        delay = 0xA;
    } else if (menu->w[(0xB8 - 0xB0) / 4]->vt->get_selected_index(menu->w[(0xB8 - 0xB0) / 4]) == 3) {
        preview = menu->w[(0x100 - 0xB0) / 4];
        delay = 3;
    } else if (menu->w[(0xB8 - 0xB0) / 4]->vt->get_selected_index(menu->w[(0xB8 - 0xB0) / 4]) == 4) {
        preview = menu->w[(0xF4 - 0xB0) / 4];
        delay = 0xA;
    }

    if (preview != NULL) {
        if (menu->w[(0xC0 - 0xB0) / 4]->vt->xDC(menu->w[(0xC0 - 0xB0) / 4]) != 0) {
            if (menu->w[(0xC0 - 0xB0) / 4]->vt->xD8(menu->w[(0xC0 - 0xB0) / 4]) == 0 && preview->vt->xD8(preview) == 0) {
                preview->vt->xD4(preview, delay);
            }
        } else if (preview->vt->xDC(preview) != 0) {
            if (preview->vt->xD8(preview) == 0 && menu->w[(0xC0 - 0xB0) / 4]->vt->xD8(menu->w[(0xC0 - 0xB0) / 4]) == 0) {
                menu->w[(0xC0 - 0xB0) / 4]->vt->xD4(menu->w[(0xC0 - 0xB0) / 4], 0x14);
            }
        } else if (menu->w[(0xC0 - 0xB0) / 4]->vt->xD8(menu->w[(0xC0 - 0xB0) / 4]) == 0 && preview->vt->xD8(preview) == 0) {
            menu->w[(0xC0 - 0xB0) / 4]->vt->xD4(menu->w[(0xC0 - 0xB0) / 4], 0x14);
        }
    }

    if (menu->w[(0xB8 - 0xB0) / 4]->vt->get_selected_index(menu->w[(0xB8 - 0xB0) / 4]) == 4) {
        if (menu->w[(0xF8 - 0xB0) / 4]->vt->xC0(menu->w[(0xF8 - 0xB0) / 4]) != 0) {
            if (menu->w[(0xF8 - 0xB0) / 4]->vt->get_selected_index(menu->w[(0xF8 - 0xB0) / 4]) == 1) {
                menu->w[(0xF4 - 0xB0) / 4]->vt->xD4(menu->w[(0xF4 - 0xB0) / 4], 0);
            }
        } else if (menu->w[(0xF4 - 0xB0) / 4]->vt->xD8(menu->w[(0xF4 - 0xB0) / 4]) != 0) {
            menu->w[(0xF8 - 0xB0) / 4]->vt->xA4(menu->w[(0xF8 - 0xB0) / 4], 0);
        }
    }

    if (menu->w[(0xB8 - 0xB0) / 4]->vt->xC0(menu->w[(0xB8 - 0xB0) / 4]) != 0) {
        mp_game_options_set_rows(menu);
    }
    if (menu->w[(0xBC - 0xB0) / 4]->vt->xC0(menu->w[(0xBC - 0xB0) / 4]) != 0) {
        mp_game_options_update_map_preview(menu);
    }
    mp_game_options_update_option_state(menu);

    if (button == 5) {
        mp_menu_play_sound(0x10);
        handled = 1;
        context->next_screen = 0x1A;
    } else if (button == 7 && menu->focused_item == 0x21) {
        mp_menu_play_sound(0x53);
        mp_menu_show_eight_toggle_screen(mp_menu_manager, menu->toggle_flags, 0);
    } else if (button == 7 && menu->focused_item == 0x22) {
        s32 choices[4];
        s32 *weapon_allowed = func_L00_00764E48(menu->w[(0xBC - 0xB0) / 4]->vt->get_selected_index(menu->w[(0xBC - 0xB0) / 4]));
        s32 j, j2;

        for (j = 0; j < 4; j++) {
            if (weapon_allowed[j] == 0) {
                choices[j] = -1;
            } else {
                choices[j] = menu->team_flags[j] == 1;
            }
        }
        mp_menu_play_sound(0x54);
        mp_menu_show_four_toggle_screen(mp_menu_manager, choices, 0);
        for (j2 = 0; j2 < 4; j2++) {
            if (choices[j2] != -1) {
                menu->team_flags[j2] = choices[j2] == 1;
            }
        }
    } else if (button == 6 || (button == 7 && menu->focused_item == 0x23)) {
        mp_menu_play_sound(0x11);
        handled = 1;
        mp_game_options_apply(menu);
        context->next_screen = 0x19;
    }

    if (menu->focused_item != -1) {
        mp_screen_set_hint(menu, menu->w[menu->focused_item]->vt->get_hint(menu->w[menu->focused_item]));
    } else {
        mp_screen_set_hint(menu, 0xFFFFFFFF);
    }
    return handled;
}
