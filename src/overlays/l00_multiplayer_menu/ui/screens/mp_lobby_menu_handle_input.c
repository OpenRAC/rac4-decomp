#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Widget Widget;

typedef struct {
    u8 pad0[0x18];
    s32 (*f18)(Widget *, s32);
    void (*f1C)(Widget *);
    s32 (*set_state)(Widget *, s32, s32);
    u8 pad24[0x44 - 0x24];
    u32 (*get_hint)(Widget *);
    u8 pad48[0x88 - 0x48];
    void (*f88)(Widget *, s32);
    s32 (*f8C)(Widget *);
    s32 (*f90)(Widget *);
    s32 (*f94)(Widget *);
    u8 pad98[0xA4 - 0x98];
    void (*fA4)(Widget *, s32);
    s32 (*fA8)(Widget *);
    u8 padAC[0xE8 - 0xAC];
    void (*set_text)(Widget *, char *);
} WidgetVtbl;

struct Widget {
    u8 pad0[0x58];
    WidgetVtbl *vt;
    u8 pad5C[0x284 - 0x5C];
    char typed_text[0xCC];
    s32 f350;
    u8 pad354[0x358 - 0x354];
    s32 f358;
    u8 f35C;
};

typedef struct {
    u8 pad0[0x5C];
    char chat_buffer[0x54];
    Widget *items[0x60];
    s32 focused_item;
    u8 f234;
    u8 pad235[0x240 - 0x235];
    s32 element_id_base;
    u8 pad244[0x260 - 0x244];
    u8 f260;
    u8 pad261;
    u8 f262;
    u8 pad263[0x298 - 0x263];
    u8 f298;
    u8 f299;
    u8 pad29A[0x2A4 - 0x29A];
    s32 enter_time;
    Widget *keyboard;
    u8 pad2AC[0x2B8 - 0x2AC];
    u8 is_typing;
} LobbyScreen;

typedef struct {
    u8 pad0[0x1C];
    s32 player_id;
} Entry;

typedef struct {
    s32 f0;
    s32 count;
    Entry **list;
} Group;

typedef struct {
    u8 f0;
    s32 f4;
    u8 pad8[0x30 - 8];
    Group groups[1];
} Ignored;

typedef struct {
    u8 pad0[0x4C];
    Ignored *ignore_list;
} MpSession;

typedef struct {
    u8 pad0[0x104];
    u8 client_indices[10];
    u8 ready_states[10];
    u8 pad118[0x174 - 0x118];
    s32 player_ids[10];
    u8 pad19C[0x1A0 - 0x19C];
    s32 start_time;
    u8 pad1A4[0x1A6 - 0x1A4];
    u8 player_count;
} MatchSetup;

typedef struct {
    u8 pad0[0x10];
    s32 client_index;
    u8 pad14[0x34 - 0x14];
    s32 player_id;
    u8 pad38[0x124 - 0x38];
    s32 f124;
    u8 pad128[0x218 - 0x128];
    s32 network_time;
    u8 pad21C[0x250 - 0x21C];
    u8 f250;
    u8 f251;
    u8 pad252[0x2DC - 0x252];
    s32 f2DC;
    u8 pad2E0[0x490 - 0x2E0];
    u8 settings_block[0x100];
} OnlineSessionState;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8;
} Popup;

typedef struct {
    u8 pad0[0x108];
    Popup *popup;
} Ui;

typedef struct {
    u8 pad0[0x470];
} Request;

extern OnlineSessionState online_session_state;
extern MatchSetup *match_setup;
extern Ui *mp_menu_manager;
extern char mp_lobby_screen_empty_label[];
extern MpSession *mp_session;
extern s32 usb_keyboard_events[];

extern s32 libc_memset(void *, s32, s32);
extern char *libc_strcpy(char *, const char *);
extern s32 libc_strlen(const char *);
extern s32 net_is_player_ignored(s32);
extern void net_match_setup_publish(void);
extern s32 net_is_player_barred(s32);
extern s32 net_kicked_ids_take(s32);
extern void net_game_set_status(s32);
extern void voice_player_set_muted(u32, u32);
extern char *text_get(s32);
extern s32 gui_element_get_position_level(s32, f32 *, f32 *);
extern s32 usb_keyboard_caps_lock_is_on(void);
extern s32 mp_chat_send_message(char *, s32, s32);
extern s32 mp_game_settings_construct(Request *);
extern void mp_game_settings_destructor(Request *, s32);
extern s32 mp_game_setting_index(s32);
extern void mp_game_setting_value_set(Request *, s32, s32);
extern void mp_game_setting_write(Request *, s32, u8 *);
extern s32 mp_menu_show_message_box(void *, const char *, const char *, s32, s32 (*)(void), s32, f32, s32);
extern s32 mp_menu_show_player_picker(void *, const char *, s32, s32 (*)(void), f32, f32);
extern void mp_menu_show_game_info(void *, s32, s32 (*)(void));
extern s32 mp_lobby_must_abort(void);
extern s32 mp_screen_input_selected_widget(LobbyScreen *, s32);
extern void mp_screen_set_hint(LobbyScreen *, u32);
extern void mp_screen_trim_widget_text(LobbyScreen *, s32, s32);
extern void mp_keyboard_update_key_labels(Widget *);
extern s16 mp_keyboard_is_submitted(Widget *);
extern char *mp_keyboard_get_trimmed_text(Widget *);
extern void mp_keyboard_clear(Widget *);
extern void mp_keyboard_select_shift_layout(Widget *);
extern void mp_keyboard_select_base_layout(Widget *);
extern s32 mp_lobby_menu_can_start(LobbyScreen *);
extern s32 mp_lobby_menu_select(LobbyScreen *);
extern s32 mp_lobby_menu_confirm_leave(LobbyScreen *);
extern void mp_lobby_menu_update_hint(LobbyScreen *);
extern void mp_lobby_menu_refresh_roster(LobbyScreen *);
extern void mp_lobby_menu_update_status_button(LobbyScreen *);
extern s32 mp_lobby_menu_handle_pads(LobbyScreen *);
extern void mp_lobby_update_average_rank(LobbyScreen *);
extern void mp_lobby_menu_leave_game(LobbyScreen *, s32);
extern void mp_lobby_menu_refresh_game_info(LobbyScreen *);
extern void mp_lobby_menu_start_game(LobbyScreen *);
extern void mp_lobby_chat_log_refresh(LobbyScreen *);
extern s32 mp_lobby_send_game_invite(LobbyScreen *, s32);
extern void mp_menu_play_sound(s32);
extern void mp_menu_scrollbar_place(s32, s32, s32, s32, s32, s32, s32, s32);

/* The message box that is open, if any. */
static __inline__ Popup *open_popup(Ui *ui) {
    Popup *popup = ui->popup;
    Popup *open = 0;

    if (popup != 0) {
        open = (popup->fA8 ^ 1) ? 0 : popup;
    }
    return open;
}

/* The list of ignored players that is shown, if any. */
static __inline__ Group *ignored_group(Ignored *p) {
    Group *g = 0;

    if (p->f0 != 0 && p->f4 >= 0) {
        g = &p->groups[p->f4];
    }
    return g;
}

/* Whether a player is ignored. */
static __inline__ u8 is_ignored(Ignored *p, s32 id) {
    s32 found = 0;
    s32 i;
    Group *g = ignored_group(p);

    if (g != 0) {
        for (i = 0; i < g->count; i++) {
            if (g->list[i]->player_id == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Starts the countdown of the game and tells the other players. */
static __inline__ void start_countdown(void) {
    Request request;

    mp_game_settings_construct(&request);
    mp_game_setting_value_set(&request, mp_game_setting_index(0x44), 1);
    mp_game_setting_write(&request, 0x44, online_session_state.settings_block);
    match_setup->ready_states[0] = 7;
    match_setup->start_time = online_session_state.network_time + 4000;
    net_game_set_status(2);
    net_match_setup_publish();
    mp_game_settings_destructor(&request, 2);
}

/* Shows the list of players again in place of the message line. */
static __inline__ void show_list(LobbyScreen *self) {
    mp_menu_play_sound(0x94);
    self->is_typing = 0;
    self->items[51]->vt->set_state(self->items[51], 2, 0);
    self->items[50]->vt->set_state(self->items[50], 4, 0);
}

/*
 * Input of the lobby: the message line, the list of players, the start of the game and invitations. The one do while (0)
 * stands where plain wording loads two arguments of a call in the other order.
 */
s32 mp_lobby_menu_handle_input(LobbyScreen *self, s32 button) {
    Ignored *ignored = mp_session->ignore_list;
    Ui *ui = mp_menu_manager;
    s32 result;
    s32 i;

    if (self->f262 == 0) {
        mp_lobby_menu_refresh_game_info(self);
    } else {
        mp_lobby_menu_update_status_button(self);
        mp_lobby_menu_refresh_roster(self);
        mp_lobby_update_average_rank(self);
    }
    if (open_popup(ui) != 0) {
        return 0;
    }
    if (self->f299 != 0) {
        char *title = text_get(0x33E9);

        mp_menu_show_message_box(ui, title, text_get(0x3634), 4, mp_lobby_must_abort, 0, 0.6f, 0);
        self->f299 = 0;
    }
    {
        s32 first = self->items[9]->vt->f90(self->items[9]);
        s32 visible = self->items[9]->vt->f8C(self->items[9]);
        s32 total = self->items[9]->vt->f94(self->items[9]);

        mp_menu_scrollbar_place(first, visible, total, self->element_id_base | 0x17, self->element_id_base | 0x18, self->element_id_base | 0x16, self->element_id_base | 0x15, self->element_id_base | 0x13);
    }
    mp_lobby_menu_update_hint(self);
    mp_lobby_chat_log_refresh(self);
    for (i = 0; i < 10; i++) {
        if (match_setup->client_indices[i] != 0xFF) {
            if (net_is_player_ignored(match_setup->player_ids[i])) {
                voice_player_set_muted(match_setup->client_indices[i], 1);
            } else {
                voice_player_set_muted(match_setup->client_indices[i], 0);
            }
        }
    }
    if (online_session_state.f251 != 0 || online_session_state.f2DC != 0) {
        mp_menu_show_message_box(ui, mp_lobby_screen_empty_label, text_get(0x131F), 4, 0, 0, 0.6f, 0);
        mp_lobby_menu_leave_game(self, 0);
        return 1;
    }
    if (match_setup != 0) {
        s32 at;

        for (at = 0; at < 10; at++) {
            if (match_setup->client_indices[at] == online_session_state.client_index && match_setup->ready_states[at] == 5) {
                mp_lobby_menu_leave_game(self, 1);
                return 1;
            }
        }
        if (match_setup->ready_states[0] < 7) {
            if (self->is_typing == 0 && mp_lobby_menu_handle_pads(self)) {
                return 1;
            }
        } else if (online_session_state.f251 == 0) {
            if (match_setup->start_time != -1 && (online_session_state.network_time + 6000 < match_setup->start_time || online_session_state.network_time >= match_setup->start_time)) {
                mp_lobby_menu_start_game(self);
                return 1;
            }
        }
        if (online_session_state.f251 == 0 && online_session_state.f250 != 0 && self->f260 != 0 && self->is_typing == 0 && button == 6 &&
            self->enter_time + 2000 < online_session_state.network_time && match_setup->ready_states[0] < 7 && mp_lobby_menu_can_start(self)) {
            start_countdown();
            return 1;
        }
    }
    if (usb_keyboard_events[0] != 0 && self->is_typing == 0) {
        if (usb_keyboard_caps_lock_is_on()) {
            mp_keyboard_select_shift_layout(self->keyboard);
        } else {
            mp_keyboard_select_base_layout(self->keyboard);
        }
        mp_menu_play_sound(0x93);
        self->is_typing = 1;
        self->items[51]->vt->set_state(self->items[51], 4, 0);
        self->items[50]->vt->set_state(self->items[50], 2, 0);
        self->focused_item = 51;
    }
    if ((u32)(self->focused_item - 10) < 9 && button == 2) {
        if (self->focused_item - 9 != match_setup->player_count) {
            mp_menu_play_sound(3);
            self->f234 = 1;
        }
    } else if ((u32)(self->focused_item - 11) < 9 && button == 1) {
        mp_menu_play_sound(3);
        self->f234 = 1;
    } else if (self->focused_item == 10 && button == 1) {
        mp_menu_play_sound(0x92);
        self->f234 = 1;
    } else if (self->focused_item == 19 && button == 2) {
        mp_menu_play_sound(0x92);
        self->f234 = 1;
    }
    if (self->focused_item == 51 && self->is_typing != 0 && open_popup(ui) == 0) {
        Widget *line;
        s32 used;
        u32 id;

        if (button == 5) {
            show_list(self);
            self->focused_item = 50;
            mp_screen_set_hint(self, self->items[50]->vt->get_hint(self->items[50]));
            mp_keyboard_clear(self->keyboard);
            self->items[50]->vt->set_text(self->items[50], mp_lobby_screen_empty_label);
            return 1;
        }
        used = self->keyboard->vt->f18(self->keyboard, button);
        if (used == 0 && mp_keyboard_is_submitted(self->keyboard)) {
            self->items[50]->vt->set_text(self->items[50], mp_lobby_screen_empty_label);
            if (libc_strlen(mp_keyboard_get_trimmed_text(self->keyboard))) {
                mp_chat_send_message(mp_keyboard_get_trimmed_text(self->keyboard), 0, -1);
            }
            do {
                show_list(self);
                self->focused_item = 50;
                id = self->items[50]->vt->get_hint(self->items[50]);
            } while (0);
            mp_screen_set_hint(self, id);
            mp_keyboard_clear(self->keyboard);
            return 1;
        }
        line = self->keyboard;
        if (line->f35C == 0 && (used == 0 || button == 1 || button == 2 || button == 3 || button == 4)) {
            return 1;
        }
        libc_strcpy(self->chat_buffer, line->typed_text);
        self->items[50]->vt->set_text(self->items[50], self->chat_buffer);
        mp_screen_trim_widget_text(self, 50, self->element_id_base | 4);
        return 1;
    }
    if (self->is_typing == 0) {
        if (button == 11) {
            s32 last = self->items[9]->vt->fA8(self->items[9]) - 1;
            s32 first = self->items[9]->vt->f90(self->items[9]) - 1;

            self->items[9]->vt->fA4(self->items[9], last);
            self->items[9]->vt->f88(self->items[9], first);
            self->items[8]->vt->fA4(self->items[8], last);
            self->items[8]->vt->f88(self->items[8], first);
        } else if (button == 12) {
            s32 last = self->items[9]->vt->fA8(self->items[9]) + 1;
            s32 first = self->items[9]->vt->f90(self->items[9]) + 1;

            self->items[9]->vt->fA4(self->items[9], last);
            self->items[9]->vt->f88(self->items[9], first);
            self->items[8]->vt->fA4(self->items[8], last);
            self->items[8]->vt->f88(self->items[8], first);
        } else if (button == 15) {
            if (match_setup != 0 && match_setup->ready_states[0] < 7) {
                mp_menu_play_sound(0x90);
                mp_menu_show_game_info(mp_menu_manager, online_session_state.f124, mp_lobby_must_abort);
                mp_menu_play_sound(0x91);
                return 1;
            }
        }
    }
    if (button == 5) {
        mp_lobby_menu_confirm_leave(self);
        return 1;
    }
    if (button == 8 && match_setup->ready_states[0] < 7) {
        char name[0x10];
        f32 x, y;
        s32 id;

        libc_memset(name, 0, 0x10);
        gui_element_get_position_level(self->element_id_base | 0x22, &x, &y);
        id = mp_menu_show_player_picker(ui, text_get(0xFD0), self->f298, mp_lobby_must_abort, x, y);
        if (self->keyboard->f358 & 1) {
            mp_keyboard_update_key_labels(self->keyboard);
        }
        self->keyboard->vt->f1C(self->keyboard);
        self->keyboard->f350 = 0x3F;
        if (id != -1) {
            mp_menu_play_sound(0x95);
            if (id == online_session_state.player_id) {
                mp_menu_show_message_box(ui, mp_lobby_screen_empty_label, text_get(0x3635), 4, 0, 0, 0.6f, 0);
            } else if (is_ignored(ignored, id)) {
                mp_menu_show_message_box(ui, mp_lobby_screen_empty_label, text_get(0x3631), 4, 0, 0, 0.6f, 0);
            } else if (online_session_state.f250 == 0 && net_is_player_barred(id)) {
                mp_menu_show_message_box(ui, mp_lobby_screen_empty_label, text_get(0x3636), 4, 0, 0, 0.6f, 0);
            } else if (online_session_state.f250 != 0 && net_is_player_barred(id)) {
                char *title = text_get(0x1031);

                if (mp_menu_show_message_box(ui, title, text_get(0x3637), 3, mp_lobby_must_abort, 0, 0.6f, 0) == 1) {
                    net_kicked_ids_take(id);
                    mp_lobby_send_game_invite(self, id);
                }
            } else {
                mp_lobby_send_game_invite(self, id);
            }
        }
        return 1;
    }
    result = 0;
    if (match_setup == 0 || match_setup->ready_states[0] < 7) {
        if (button == 7) {
            result = mp_lobby_menu_select(self);
        }
        if (result == 0) {
            result = mp_screen_input_selected_widget(self, button);
        }
        if (result != 0) {
            return 1;
        }
    }
    return result;
}
