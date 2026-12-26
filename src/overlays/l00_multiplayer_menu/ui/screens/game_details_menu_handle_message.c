#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef s32 (*DialogPredicate)(void);
s32 mp_menu_show_message_box(void *, s32, s32, s32, DialogPredicate, s32, f32, s32);

typedef struct Widget Widget;

typedef struct WidgetMethods {
    u8 _p0[0x20];
    void (*set_state)(Widget *, s32, s32);
    u8 _p24[4];
    void (*set_name)(Widget *, s32);
    u8 _p2C[0x44 - 0x2C];
    s32 (*get_id_base)(Widget *);
    u8 _p48[0x54 - 0x48];
    void (*set_font)(Widget *, s32);
    u8 _p58[0xA8 - 0x58];
    s32 (*get_selected)(Widget *);
} WidgetMethods;

struct Widget {
    u8 _p0[0x58];
    WidgetMethods *vt;
};

typedef struct GameInfo {
    u8 _p0[0x30];
    s32 x30;
} GameInfo;

typedef struct GameDetailsMenu {
    u8 _p0[0xB0];
    Widget *items[0x60];
    s32 focused_item;
    u8 _p234[0x240 - 0x234];
    s32 gui_id_base;
    u8 _p244[0x260 - 0x244];
    s32 x260;
    s32 x264;
    u8 _p268[4];
    GameInfo *game_info;
    u8 _p270[0x284 - 0x270];
    s32 player_ids[16];
} GameDetailsMenu;

typedef struct PopupScreen {
    u8 _p0[0xA8];
    u8 xA8;
} PopupScreen;

typedef struct MpMenuManager {
    u8 _p0[0xD8];
    s32 player_details_screen;
    u8 _pDC[0x108 - 0xDC];
    PopupScreen *popup;
    u8 _p10C[0x118 - 0x10C];
    s32 next_screen;
} MpMenuManager;

extern MpMenuManager *mp_menu_manager;
extern s32 D_00172430[];

extern s32 text_get(s32);
extern void mp_menu_scrollbar_place(s32, s32, s32, s32, s32, s32, s32, s32);
extern void game_details_menu_refresh(GameDetailsMenu *, s32);
extern void mp_game_settings_construct(void *);
extern void mp_game_settings_load_from_game_info(void *, GameInfo *);
extern s32 mp_game_setting_index(s32);
extern s32 mp_game_setting_value_get(void *, s32);
extern void mp_game_settings_destructor(void *, s32);
extern s32 mp_screen_input_selected_widget(GameDetailsMenu *, s32);
extern void mp_screen_set_hint(GameDetailsMenu *, u32);
extern void sound_update(void);
extern void mp_menu_play_sound(s32);
extern s32 mp_game_join_with_dialogs(s32, s32, s32, s32);
extern void mp_player_details_set_player(s32, s32, s32);
extern void game_details_menu_color_weapon_items(GameDetailsMenu *);

/* Handles a message for the game details screen: refreshes the details, joins the game on the
   join button or opens the chosen player, and leaves the screen with a popup when the game no
   longer exists. Returns 1 when the message ends the screen's work. */
s32 game_details_menu_handle_message(GameDetailsMenu *menu, s32 msg) {
    u8 attributes[0x470];
    PopupScreen *popup;
    PopupScreen *active_popup;
    s32 t;
    s32 force_refresh;
    s32 player_row;
    s32 o;
    s32 title_text;
    MpMenuManager *manager;

    popup = mp_menu_manager->popup;
    active_popup = 0;
    if (popup != 0 && popup->xA8 == 1) {
        active_popup = popup;
    }
    if (active_popup != 0) {
        return 0;
    }
    t = menu->gui_id_base;
    mp_menu_scrollbar_place(0, 9, 8, t | 0x1A, t | 0x1B, t | 0x19, t | 0x18, t | 0x16);
    force_refresh = 0;
    if (msg == 6 || (menu->focused_item == 0x1E && msg == 7)) {
        force_refresh = 1;
    }
    game_details_menu_refresh(menu, force_refresh);
    if (menu->game_info == 0 || menu->game_info->x30 == 0) {
        if (D_00172430[0] < 10) {
            manager = mp_menu_manager;
            title_text = text_get(0x2440);
            mp_menu_show_message_box(manager, title_text, text_get(0x131F), 4, 0, 0, 0.6f, 0);
        }
        mp_menu_manager->next_screen = 0x2A;
        return 1;
    }
    mp_game_settings_construct(attributes);
    mp_game_settings_load_from_game_info(attributes, menu->game_info);
    if (mp_game_setting_value_get(attributes, mp_game_setting_index(0x44)) == 1) {
        menu->items[30]->vt->set_state(menu->items[30], 3, 0);
    } else {
        menu->items[30]->vt->set_state(menu->items[30], 4, 0);
    }
    if (mp_screen_input_selected_widget(menu, msg) != 1) {
        if (msg != 7) {
            goto rest;
        }
        sound_update();
        if (menu->focused_item == 0x1E && menu->game_info != 0) {
            mp_menu_play_sound(0x88);
            menu->items[30]->vt->set_name(menu->items[30], text_get(0x1184));
            menu->items[30]->vt->set_font(menu->items[30], 0);
            if (mp_game_join_with_dialogs(menu->x264, menu->x260, 0, 0) == 0) {
                menu->items[30]->vt->set_name(menu->items[30], text_get(0xF8C));
                menu->items[30]->vt->set_font(menu->items[30], 0);
            }
        } else {
            if (menu->focused_item != 2) {
                goto rest;
            }
            player_row = menu->items[2]->vt->get_selected(menu->items[2]);
            if ((u32)player_row < 16) {
                o = mp_menu_manager->player_details_screen;
                if (o != 0) {
                    mp_menu_play_sound(0x4C);
                    mp_player_details_set_player(o, menu->player_ids[player_row], 0);
                    mp_menu_manager->next_screen = 0x1D;
                }
            }
        }
    }
    mp_game_settings_destructor(attributes, 2);
    return 1;
rest:
    if (menu->focused_item != -1) {
        mp_screen_set_hint(menu, menu->items[menu->focused_item]->vt->get_id_base(menu->items[menu->focused_item]));
    } else {
        mp_screen_set_hint(menu, 0xFFFFFFFF);
    }
    game_details_menu_color_weapon_items(menu);
    mp_game_settings_destructor(attributes, 2);
    return 0;
}
