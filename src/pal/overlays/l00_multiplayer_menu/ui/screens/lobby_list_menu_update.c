/* cflags: -fno-cse-follow-jumps */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct WidgetMethods {
    u8 _p0[0x20];
    void (*show)(void *, s32, s32);
    u8 _p24[0x44 - 0x24];
    s32 (*get)(void *);
} WidgetMethods;

typedef struct Widget {
    u8 _p0[0x4C];
    s32 game_id;
    u8 _p50[0x58 - 0x50];
    WidgetMethods *vt;
} Widget;

typedef struct LobbyListMenu {
    u8 _p0[0xB0];
    Widget *items[0x10];
    Widget *xF0;
    u8 _pF4[4];
    Widget *xF8;
    u8 _pFC[0x230 - 0xFC];
    s32 focused_item;
    u8 _p234[0xCBC - 0x234];
    s32 entry_count;
    s32 page_offset;
    s32 refresh_frames;
    u8 _pCC8[0x112C - 0xCC8];
    u8 x112C;
} LobbyListMenu;

typedef struct MpMenuManager {
    u8 _p0[0x94];
    s32 create_game_menu;
    u8 _p98[0x118 - 0x98];
    s32 next_screen;
} MpMenuManager;

typedef struct MpSession {
    u8 _p0[0x44];
    void *game_list;
} MpSession;

extern MpMenuManager *mp_menu_manager;
extern MpSession *mp_session_pal;
extern u8 lobby_list_blank_message[];

extern void mp_menu_play_sound(s32 id);
extern s32 text_get(s32);
extern s32 mp_menu_show_message_box_pal(MpMenuManager *a0, s32 a1, void *a2, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);
extern s32 mp_screen_input_selected_widget(LobbyListMenu *, s32);
extern void mp_screen_set_hint(LobbyListMenu *, u32);
extern void lobby_list_menu_fill_rows(LobbyListMenu *);
extern void lobby_list_menu_log_out_account(LobbyListMenu *);
extern void lobby_list_menu_close_session(LobbyListMenu *);
extern void create_game_menu_reset_pal(s32);
extern void mp_game_list_request_refresh(void *);
extern s32 lobby_list_menu_join(LobbyListMenu *, s32);

/* Input of the lobby list screen. Keeps the 16 rows current, pages with inputs 14 and 15,
   refreshes on request (at most once every 150 frames), opens the create game screen, joins the
   chosen row, and on back asks for confirmation before signing out. */
s32 lobby_list_menu_update(LobbyListMenu *menu, s32 input) {
    MpMenuManager *menu_state = mp_menu_manager;
    s32 v;
    void *session_list;
    Widget *it;
    MpMenuManager *c;
    MpMenuManager *c2;
    s32 page_offset;
    s32 page_step;

    menu->xF0->vt->show(menu->xF0, 4, 0);
    v = menu->refresh_frames + 1;
    menu->refresh_frames = v;
    if (v > 0x96) {
        menu->xF8->vt->show(menu->xF8, 4, 0);
    } else {
        if (menu->focused_item == 0x12) {
            menu->focused_item = 0x10;
        }
        menu->xF8->vt->show(menu->xF8, 3, 0);
    }
    v = menu->focused_item;
    if (v != -1) {
        it = menu->items[v];
        mp_screen_set_hint(menu, it->vt->get(it));
    } else {
        mp_screen_set_hint(menu, 0xFFFFFFFF);
    }
    if (menu->refresh_frames == 0x19) {
        lobby_list_menu_fill_rows(menu);
    }
    if (mp_screen_input_selected_widget(menu, input) != 0) {
        return 1;
    }
    if (input == 5) {
        mp_menu_play_sound(5);
        c = mp_menu_manager;
        if (mp_menu_show_message_box_pal(c, text_get(0xF64), (void *)text_get(0x1031), 3, 0.6f, 0, 0, 0) != 1) {
            return 1;
        }
        lobby_list_menu_log_out_account(menu);
        lobby_list_menu_close_session(menu);
    }
    if (input == 7) {
        v = menu->focused_item;
        if (v == 0x10) {
            create_game_menu_reset_pal(menu_state->create_game_menu);
            mp_menu_manager->next_screen = 0xC;
        } else if (v == 0x12) {
            session_list = mp_session_pal;
            if (session_list != NULL) {
                session_list = ((MpSession *)session_list)->game_list;
            } else {
                session_list = NULL;
            }
            if (session_list == NULL) {
                return 0;
            }
            mp_game_list_request_refresh(session_list);
            menu->refresh_frames = 0;
        } else if ((u32)v < 0x10) {
            if (lobby_list_menu_join(menu, menu->items[v]->game_id) != 0) {
                mp_menu_manager->next_screen = 0x21;
                menu->x112C = 1;
            } else {
                c2 = mp_menu_manager;
                mp_menu_show_message_box_pal(c2, text_get(0x1FCF), lobby_list_blank_message, 4, 0.6f, 0, 0, 0);
            }
            return 1;
        }
    } else if ((u32)(input - 14) < 2) {
        if (menu->entry_count <= 0x10) {
            return 0;
        }
        page_step = 0x10;
        if (input == 14) {
            page_step = -0x10;
        }
        page_offset = menu->page_offset + page_step;
        if (page_offset >= 0 && page_offset < menu->entry_count) {
            menu->page_offset = page_offset;
        }
        lobby_list_menu_fill_rows(menu);
    }
    return 0;
}
