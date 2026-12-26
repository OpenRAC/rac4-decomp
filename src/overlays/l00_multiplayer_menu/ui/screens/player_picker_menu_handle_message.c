#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef s32 (*DialogPredicate)(void);
s32 mp_lobby_must_abort(void);
s32 mp_menu_show_message_box(void *, s32, s32, s32, DialogPredicate, s32, f32, s32);

typedef struct MpMenuManager {
    u8 _p0[0x118];
    s32 next_screen;
} MpMenuManager;

typedef struct Widget Widget;

typedef struct WidgetMethods {
    u8 _p0[0x44];
    s32 (*get_id_base)(Widget *);
    u8 _p48[0xA8 - 0x48];
    s32 (*get_selected)(Widget *);
} WidgetMethods;

struct Widget {
    u8 _p0[0x58];
    WidgetMethods *vt;
};

typedef struct PlayerPickerMenu {
    u8 _p0[0xB0];
    Widget *items[0x60];
    s32 focused_item;
    u8 _p234[0x26C - 0x234];
    u8 x26C;
    u8 _p26D[7];
    s32 x274;
    u8 _p278[0x840 - 0x278];
    s32 x840;
    u8 _p844[0xE08 - 0x844];
    s32 listed_player_count;
} PlayerPickerMenu;

typedef struct OnlineSessionState {
    u8 _p0[0x10];
    s32 local_client_id;
} OnlineSessionState;

extern u8 *match_setup;
extern OnlineSessionState online_session_state;
extern MpMenuManager *mp_menu_manager;

extern s32 text_get(s32);
extern void player_picker_menu_refresh_online_friends(PlayerPickerMenu *);
extern void player_picker_menu_refresh_clan_members(PlayerPickerMenu *);
extern void player_picker_menu_refresh_listed_players(PlayerPickerMenu *);
extern void player_picker_menu_choose_online_friend(PlayerPickerMenu *);
extern void player_picker_menu_choose_clan_member(PlayerPickerMenu *);
extern void player_picker_menu_choose_listed_player(PlayerPickerMenu *);
extern void player_picker_menu_enter_name(PlayerPickerMenu *);
extern s32 mp_screen_input_selected_widget(PlayerPickerMenu *, s32);
extern void mp_screen_set_hint(PlayerPickerMenu *, u32);

/* Handles a message for the player picker screen: on confirm it opens the chosen player list or
   name entry, or shows a popup when that list is empty. Also leaves the screen when the local
   player's slot is in state 5. Returns 1 when the message is consumed. */
s32 player_picker_menu_handle_message(PlayerPickerMenu *menu, s32 msg)
{
    u8 *room;
    MpMenuManager *manager;
    s32 slot;
    s32 i;
    s32 choice;
    s32 done;
    s32 title_text;
    s32 selected;

    room = match_setup;
    if (room != NULL) {
        slot = -1;
        for (i = 0; i < 10; i++) {
            if ((room + i)[0x104] == online_session_state.local_client_id) {
                slot = i;
                break;
            }
        }
        if (room != NULL && slot >= 0 && (room + slot)[0x10E] == 5) {
            mp_menu_manager->next_screen = 0x2A;
            return 1;
        }
    }
    player_picker_menu_refresh_online_friends(menu);
    player_picker_menu_refresh_clan_members(menu);
    player_picker_menu_refresh_listed_players(menu);
    if (msg == 7) {
        done = 0;
        choice = menu->items[1]->vt->get_selected(menu->items[1]);
        if (menu->x26C != 0) {
            if (choice == 0) {
                if (menu->x840 > 0) {
                    player_picker_menu_choose_clan_member(menu);
                    done = 1;
                } else {
                    manager = mp_menu_manager;
                    title_text = text_get(0x3645);
                    mp_menu_show_message_box(manager, title_text, text_get(0x101B), 4, mp_lobby_must_abort, 0, 0.6f, 0);
                }
            }
        } else {
            switch (choice) {
            case 0:
                if (menu->x274 > 0) {
                    player_picker_menu_choose_online_friend(menu);
                    done = 1;
                } else {
                    manager = mp_menu_manager;
                    title_text = text_get(0x3645);
                    mp_menu_show_message_box(manager, title_text, text_get(0x101A), 4, mp_lobby_must_abort, 0, 0.6f, 0);
                }
                break;
            case 1:
                if (menu->x840 > 0) {
                    player_picker_menu_choose_clan_member(menu);
                    done = 1;
                } else {
                    manager = mp_menu_manager;
                    title_text = text_get(0x3645);
                    mp_menu_show_message_box(manager, title_text, text_get(0x101B), 4, mp_lobby_must_abort, 0, 0.6f, 0);
                }
                break;
            case 2:
                if (menu->listed_player_count > 0) {
                    player_picker_menu_choose_listed_player(menu);
                    done = 1;
                } else {
                    manager = mp_menu_manager;
                    title_text = text_get(0x3645);
                    mp_menu_show_message_box(manager, title_text, text_get(0x3434), 4, mp_lobby_must_abort, 0, 0.6f, 0);
                }
                break;
            case 3:
                player_picker_menu_enter_name(menu);
                done = 1;
                break;
            }
        }
        if (done == 1) {
            mp_menu_manager->next_screen = 0x2A;
            return 1;
        }
    }
    if (mp_screen_input_selected_widget(menu, msg) != 0) {
        return 1;
    }
    selected = menu->focused_item;
    if (selected != -1) {
        mp_screen_set_hint(menu, menu->items[selected]->vt->get_id_base(menu->items[selected]));
    } else {
        mp_screen_set_hint(menu, 0xFFFFFFFF);
    }
    return 0;
}
