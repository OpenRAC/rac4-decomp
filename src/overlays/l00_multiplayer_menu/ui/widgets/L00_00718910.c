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
    s32 (*f18)(Menu *, s32);
    u8 pad1C[0x15C - 0x1C];
    void (*f15C)(Menu *, s32);
} MenuMethods;
struct Menu {
    u8 pad0[0xC];
    Menu *fC;
    u8 pad10[0x58 - 0x10];
    MenuMethods *methods;
    u8 pad5C[0xA8 - 0x5C];
    u8 fA8;
    u8 fA9;
};

typedef struct {
    u8 pad0[0x108];
    Menu *popup;
    u8 pad10C[4];
    s32 idle;
    u8 f114;
    u8 pad115[3];
    s32 f118;
} Manager;

typedef struct {
    u8 pad0[0x14];
    s32 event;
} Lobby;

typedef struct {
    u8 pad0[0x2C4];
    s32 f2C4;
} NetState;

extern s32 D_0021DDCC;
s32 mp_menu_manager = 0;
extern Lobby *mp_session;
extern NetState online_session_state;
extern s32 D_00172424[];
extern s32 mp_menu_pad_event(Manager *, s32);
extern s32 func_0015C818(void);
extern void func_L00_0071A200(Manager *);
extern s32 func_L00_00709E20(s32);
extern void func_L00_00710158(void);
extern void mp_menu_change_page(Manager *);
extern void gui_context_select(s32);
extern s32 net_get_last_result(void);
extern void net_set_last_result(s32);
extern void ez_net_ctl_get_status(u8 *, u8 *, s32);
extern s32 text_get(s32);
extern s32 mp_menu_show_message_box(Manager *, s32, s32, s32, s32, s32, s32, f32);
extern void func_L00_00708FC0(void);

static inline Menu *open_popup(Manager *self)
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
void func_L00_00718910(Manager *manager)
{
    u8 status[0x40];
    u8 message[0x40];
    s32 input;
    s32 handled = 0;
    s32 event;
    Menu *menu;

    input = mp_menu_pad_event(manager, D_0021DDCC);
    if (open_popup(manager) == 0) {
        if (func_0015C818()) {
            func_L00_0071A200(manager);
        }
        handled = func_L00_00709E20(input);
        func_L00_00710158();
        mp_menu_change_page(manager);
    } else {
        func_L00_00709E20(0);
        func_L00_00710158();
    }
    if (manager->popup != 0) {
        if (handled == 0) {
            if (manager->popup->fA9 == 1) {
                gui_context_select(4);
            }
            if (manager->popup->methods->f18(manager->popup, input) == 0) {
                manager->popup->methods->f15C(manager->popup, input);
            }
            if (manager->popup->fA9 == 1) {
                gui_context_select(0);
            }
        }
        for (menu = manager->popup->fC; menu != 0; menu = menu->fC) {
            if (menu->fA9 == 1) {
                gui_context_select(4);
            }
            menu->methods->f18(menu, 0);
            if (menu->fA9 == 1) {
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
                                func_L00_00708FC0();
                                manager->f118 = 0xE;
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
