#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Menu Menu;
typedef struct {
    u8 pad0[0x18];
    s32 (*handle_input)(Menu *, s32);
    u8 pad1C[0x15C - 0x1C];
    void (*f15C)(Menu *, s32);
} MenuMethods;
struct Menu {
    u8 pad0[0xC];
    Menu *parent;
    u8 pad10[0x58 - 0x10];
    MenuMethods *methods;
    u8 pad5C[0xA8 - 0x5C];
    u8 fA8;
    u8 is_open;
};

typedef struct {
    u8 pad0[0x108];
    Menu *popup;
    u8 pad10C[4];
    s32 idle;
    u8 f114;
    u8 pad115[3];
    s32 pending_page;
} MpMenuManager;

typedef struct {
    u8 pad0[0x14];
    s32 event;
} Lobby;

typedef struct {
    u8 pad0[0x2C4];
    s32 f2C4;
} NetState;

extern s32 first_player_pad;
s32 mp_menu_manager = 0;
extern Lobby *mp_session;
extern NetState online_session_state;
extern s32 D_00172424[];
extern s32 mp_menu_pad_event(MpMenuManager *, s32);
extern s32 net_server_message_is_pending(void);
extern void mp_web_reply_poll(MpMenuManager *);
extern s32 mp_message_process_pending(s32);
extern void mp_lobby_update(void);
extern void mp_menu_change_page(MpMenuManager *);
extern void gui_context_select(s32);
extern s32 net_get_last_result(void);
extern void net_set_last_result(s32);
extern void ez_net_ctl_get_status(u8 *, u8 *, s32);
extern s32 text_get(s32);
extern s32 mp_menu_show_message_box(MpMenuManager *, s32, s32, s32, s32, s32, s32, f32);
extern void mp_lobby_log_out(void);

static inline Menu *open_popup(MpMenuManager *self)
{
    Menu *result = 0;
    Menu *menu = self->popup;

    if (menu != 0) {
        if (menu->fA8 != 1) {
            menu = 0;
        }
        result = menu;
    }
    return result;
}

/* Per-frame update of the menu manager: handle input, run the popup and its children,
 * then react to network events, showing a message box after being idle for two seconds. */
void mp_menu_manager_update(MpMenuManager *manager)
{
    u8 status[0x40];
    u8 message[0x40];
    s32 input;
    s32 handled = 0;
    s32 event;
    Menu *menu;

    input = mp_menu_pad_event(manager, first_player_pad);
    if (open_popup(manager) == 0) {
        if (net_server_message_is_pending()) {
            mp_web_reply_poll(manager);
        }
        handled = mp_message_process_pending(input);
        mp_lobby_update();
        mp_menu_change_page(manager);
    } else {
        mp_message_process_pending(0);
        mp_lobby_update();
    }
    if (manager->popup != 0) {
        if (handled == 0) {
            if (manager->popup->is_open == 1) {
                gui_context_select(4);
            }
            if (manager->popup->methods->handle_input(manager->popup, input) == 0) {
                manager->popup->methods->f15C(manager->popup, input);
            }
            if (manager->popup->is_open == 1) {
                gui_context_select(0);
            }
        }
        for (menu = manager->popup->parent; menu != 0; menu = menu->parent) {
            if (menu->is_open == 1) {
                gui_context_select(4);
            }
            menu->methods->handle_input(menu, 0);
            if (menu->is_open == 1) {
                gui_context_select(0);
            }
        }
    }
    if (mp_menu_manager != 0) {
        event = mp_session->event;
        mp_session->event = 0;
        if (event == 0 && D_00172424[0] == 0 && net_get_last_result() == 0) {
            manager->idle = 0;
            mp_menu_change_page(manager);
            return;
        } else {
            if (manager->f114 == 0) {
                if (online_session_state.f2C4 == 2 || event == 8 || event == 2) {
                    if (++manager->idle >= 0x79) {
                        if (open_popup(manager) == 0) {
                            manager->idle = 0;
                            ez_net_ctl_get_status(status, message, 0x40);
                            if (mp_menu_show_message_box(manager, text_get(0x2ED6), text_get(0x1189), 0x28, 0, 0, 0, 0.6f) == 0x20) {
                                mp_lobby_log_out();
                                manager->pending_page = 0xE;
                                return;
                            }
                            online_session_state.f2C4 = 0;
                            net_set_last_result(0);
                            manager->idle = 0;
                        }
                    }
                    /* The disc keeps these three compares (beqz event; li 0x48, bnel; li 0x38), though both ways go on alike. */
                } else if (event != 0 && event != 0x48 && event != 0x38) {
                    mp_menu_change_page(manager);
                    return;
                }
            }
        }
        mp_menu_change_page(manager);
        return;
    }
    /* FAKEMATCH: a dead store. flow1 deletes it, but until then it keeps the jump of the return above, so the last call
     * of `mp_menu_change_page` is no block end with a (use 0) behind it and jump2 merges the calls of all arms into one. */
    event = 0;
}
