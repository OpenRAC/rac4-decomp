#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct StagingWidget StagingWidget;
typedef struct {
    u8 _p0[0x18];
    s32 (*handle_message)(StagingWidget *, s32);
    u8 _p1C[4];
    s32 (*set_state)(StagingWidget *, s32, s32);
    void (*set_state4)(StagingWidget *, s32, s32);
    u8 _p28[0x44 - 0x28];
    u32 (*get_hint)(StagingWidget *);
    u8 _p48[0x64 - 0x48];
    void (*set_color)(StagingWidget *, u32);
    u8 _p68[0x88 - 0x68];
    void (*set_scroll)(StagingWidget *, s32);
    s32 (*f8C)(StagingWidget *);
    s32 (*get_scroll)(StagingWidget *);
    s32 (*get_count)(StagingWidget *);
    u8 _p98[0xA4 - 0x98];
    void (*set_selected)(StagingWidget *, s32);
    s32 (*get_selected)(StagingWidget *);
    u8 _pAC[0xB4 - 0xAC];
    char *(*get_selected_text)(StagingWidget *);
    u8 _pB8[0xE8 - 0xB8];
    void (*set_text)(StagingWidget *, char *);
} StagingWidgetVtable;
struct StagingWidget {
    u8 _p0[0x18];
    char f18[0x40];
    StagingWidgetVtable *vt;
    u8 _p5C[0x284 - 0x5C];
    char entered_text[0x350 - 0x284];
    s32 f350;
    u8 _p354[0x35C - 0x354];
    u8 f35C;
};

typedef struct {
    u8 _p0[0x5C];
    char f5C[0xB0 - 0x5C];
    StagingWidget *items[0x60];
    s32 focused_item;
    u8 _p234[0x240 - 0x234];
    s32 gui_id_base;
    u8 _p244[0x26C - 0x244];
    s32 player_count;
    s32 player_ids[0x134];
    StagingWidget *text_entry;
    u8 _p744[0x750 - 0x744];
    u8 f750;
    u8 _p751;
    u8 f752;
} MpStagingScreen;

typedef struct {
    u8 _p0[0x1C];
    s32 account_id;
} ListedPlayer;

typedef struct {
    s32 f0;
    s32 count;
    ListedPlayer **entries;
} PlayerListPage;

typedef struct {
    u8 enabled;
    s32 front_index;
    u8 _p8[0x28 - 8];
    PlayerListPage pages[1];
} BuddyListPages;

typedef struct {
    u8 enabled;
    s32 front_index;
    u8 _p8[0x30 - 8];
    PlayerListPage pages[1];
} IgnoreListPages;

typedef struct {
    s32 account_id;
} LocalAccount;

typedef struct {
    u8 _p0[0x168];
    u8 f168;
} Obj60;

typedef struct {
    u8 _p0[0x34];
    LocalAccount *account;
    BuddyListPages *buddy_list;
    u8 _p3C[0x4C - 0x3C];
    IgnoreListPages *ignore_list;
    u8 _p50[0x60 - 0x50];
    Obj60 *channel;
} StagingSession;

typedef struct {
    u8 _p0[0xA8];
    u8 open;
} MenuPopup;

typedef struct {
    u8 _p0[0x94];
    u8 *f94;
    u8 _p98[0x108 - 0x98];
    MenuPopup *popup;
    u8 _p10C[0x118 - 0x10C];
    s32 next_screen;
} MpMenuManagerView;

typedef struct {
    s32 id;
    u8 f4;
    u8 _p5[0xC - 5];
    s32 fC;
    u8 _p10[0x2C - 0x10];
} Slot;

typedef struct {
    u8 v;
} Flag;

typedef struct {
    s32 s[4];
} Ids;

typedef struct {
    s32 s[2];
} Labels;

extern MpMenuManagerView *mp_menu_manager;
extern char mp_staging_empty_text[];
extern Ids mp_staging_choice_actions_initial;
extern char mp_staging_message_format[];
extern StagingSession *mp_session;
extern s32 usb_keyboard_events[];
extern Slot mp_lobby_slots[];

extern void *libc_memset(void *, s32, s32);
extern char *libc_strcpy(char *, char *);
extern s32 libc_strlen(char *);
extern char *libc_strncpy(char *, char *, s32);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 voice_player_is_talking(u32);
extern s32 text_get(s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_get_position_level(s32, f32 *, f32 *);
extern s32 gui_element_set_text_level(s32, char *);
extern s32 usb_keyboard_caps_lock_is_on(void);
extern void mp_lobby_log_out(void);
extern s32 mp_chat_send_message(char *, s32, s32);
extern s32 mp_lobby_slot_find(s32);
extern s32 mp_lobby_count_players(void);
extern s32 mp_lobby_send_invite(s32);
extern s32 mp_lobby_kick_player(s32);
extern void mp_lobby_disband(void);
extern s32 mp_lobby_leave(s32);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, f32, s32);
extern s32 mp_menu_show_player_picker(void *, s32, s32, s32, f32, f32);
extern s32 mp_menu_show_choice_box(void *, s32, s32 *, s32, s32, s32, s32);
extern s32 mp_screen_input_selected_widget(MpStagingScreen *, s32);
extern void mp_screen_set_selection(MpStagingScreen *, s32, s32);
extern void mp_screen_set_hint(MpStagingScreen *, u32);
extern void mp_screen_trim_widget_text(MpStagingScreen *, s32, s32);
extern void create_game_menu_reset(u8 *);
extern s16 mp_keyboard_is_submitted(StagingWidget *);
extern char *mp_keyboard_get_trimmed_text(StagingWidget *);
extern void mp_keyboard_clear(StagingWidget *);
extern void mp_keyboard_select_shift_layout(StagingWidget *);
extern void mp_keyboard_select_base_layout(StagingWidget *);
extern void mp_staging_refresh_chat_log(MpStagingScreen *);
extern void mp_staging_fill_player_list(MpStagingScreen *);
extern void mp_menu_play_sound(s32);
extern void mp_menu_scrollbar_place(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 mp_buddies_add(BuddyListPages *, s32);
extern s32 mp_buddies_remove(BuddyListPages *, s32);
extern void mp_ignore_remove(IgnoreListPages *, s32);
extern s32 mp_channel_join_game_chat(Obj60 *, s32);

/* The message box that is open, if any. */
static inline MenuPopup *open_box(MpMenuManagerView *ctx) {
    MenuPopup *box = ctx->popup;
    MenuPopup *open = NULL;

    if (box != NULL) {
        open = (box->open ^ 1) ? NULL : box;
    }
    return open;
}

/* The selected list of friends. */
static inline PlayerListPage *friend_list(BuddyListPages *p) {
    PlayerListPage *g = 0;
    if (p->enabled != 0 && p->front_index >= 0) {
        g = &p->pages[p->front_index];
    }
    return g;
}

/* The selected list of ignored players. */
static inline PlayerListPage *ignore_list(IgnoreListPages *p) {
    PlayerListPage *g = 0;
    if (p->enabled != 0 && p->front_index >= 0) {
        g = &p->pages[p->front_index];
    }
    return g;
}

/* Whether a player is a friend. */
static inline u8 is_friend(BuddyListPages *p, s32 id) {
    s32 found = 0;
    s32 i;
    PlayerListPage *g = friend_list(p);
    if (g != 0) {
        for (i = 0; i < g->count; i++) {
            if (g->entries[i]->account_id == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Whether a player is ignored. */
static inline u8 is_ignored(IgnoreListPages *p, s32 id) {
    s32 found = 0;
    s32 i;
    PlayerListPage *g = ignore_list(p);
    if (g != 0) {
        for (i = 0; i < g->count; i++) {
            if (g->entries[i]->account_id == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Whether the player himself is the host of the lobby. */
static inline u8 is_host(void) {
    Flag host;
    s32 id = mp_session->account->account_id;

    host.v = 0;
    if (id != -1) {
        host.v = id == mp_lobby_slots[0].id;
    }
    return host.v;
}

/* Whether a player's number is a real one. */
static inline s32 is_valid(s32 id) {
    s32 valid = 0;

    if (id != -1) {
        valid = 1;
    }
    return valid;
}

/* Whether a player is in the lobby; -1 asks for any player. */
static inline u8 is_present(s32 id) {
    s32 there;

    if (id == -1) {
        there = is_valid(mp_lobby_slots[0].id);
    } else {
        there = is_valid(mp_lobby_slot_find(id));
    }
    return there;
}

/* Whether a player in the lobby is ready. */
static inline u8 is_ready(s32 id) {
    Flag ready;
    s32 slot = mp_lobby_slot_find(id);

    ready.v = 0;
    if (slot != -1) {
        ready.v = mp_lobby_slots[slot].f4 != 0;
    }
    return ready.v;
}

/* The connection of a player in the lobby, or -1. */
static inline s32 connection(s32 id) {
    s32 found = -1;
    s32 slot = mp_lobby_slot_find(id);

    if (slot != -1) {
        found = mp_lobby_slots[slot].fC;
    }
    return found;
}

/* Passes a message to the text entry, which it closes when the entry is left or the text is sent. */
static inline s32 type_text(MpStagingScreen *s, s32 msg) {
    if (msg == 5) {
        s->f750 = 0;
        s->items[10]->vt->set_state(s->items[10], 2, 0);
        s->items[9]->vt->set_state(s->items[9], 4, 0);
        s->focused_item = 9;
        mp_keyboard_clear(s->text_entry);
        s->items[9]->vt->set_text(s->items[9], mp_staging_empty_text);
    } else {
        s32 used = s->text_entry->vt->handle_message(s->text_entry, msg);

        if (used == 0 && mp_keyboard_is_submitted(s->text_entry) != 0) {
            s->items[9]->vt->set_text(s->items[9], mp_staging_empty_text);
            if (libc_strlen(mp_keyboard_get_trimmed_text(s->text_entry)) != 0) {
                mp_chat_send_message(mp_keyboard_get_trimmed_text(s->text_entry), 0, -1);
            }
            s->f750 = 0;
            s->items[10]->vt->set_state(s->items[10], 2, 0);
            s->items[9]->vt->set_state(s->items[9], 4, 0);
            s->focused_item = 9;
            mp_keyboard_clear(s->text_entry);
        } else {
            if (s->text_entry->f35C != 0 || (used != 0 && msg != 1 && msg != 2 && msg != 3 && msg != 4)) {
                libc_strcpy(s->f5C, s->text_entry->entered_text);
                s->items[9]->vt->set_text(s->items[9], s->f5C);
                mp_screen_trim_widget_text(s, 9, s->gui_id_base | 0x1A);
            }
        }
    }
    return 1;
}

/* Handles a message of the lobby screen: the text entry, the menu of the player under the cursor, the buttons of the
 * host, scrolling and leaving. */
s32 mp_staging_handle_input(MpStagingScreen *screen, s32 input) {
    MpMenuManagerView *ctx = mp_menu_manager;
    StagingSession *services = mp_session;
    s32 ret = 0;
    LocalAccount *g34 = services->account;
    BuddyListPages *buddies = services->buddy_list;
    IgnoreListPages *ignores = services->ignore_list;
    Obj60 *g60 = services->channel;
    s32 leaving;
    s32 can_kick;
    s32 kick_id;
    s32 last;
    s32 i;

    if (screen->f752 != 0 || open_box(ctx) != NULL) {
        return 0;
    }
    if (!is_valid(mp_lobby_slots[0].id)) {
        ctx->next_screen = 0x2A;
    }
    if (is_host() && mp_lobby_count_players() < 5) {
        screen->items[11]->vt->set_state4(screen->items[11], 4, 0);
    } else {
        screen->items[11]->vt->set_state4(screen->items[11], 3, 0);
    }
    mp_staging_refresh_chat_log(screen);
    mp_staging_fill_player_list(screen);
    if (screen->focused_item != -1) {
        mp_screen_set_hint(screen, screen->items[screen->focused_item]->vt->get_hint(screen->items[screen->focused_item]));
    } else {
        mp_screen_set_hint(screen, -1);
    }
    gui_element_set_visible(screen->gui_id_base | 0x4C, 1);
    if (screen->focused_item == 8) {
        s32 usable = 0;
        s32 row = screen->items[8]->vt->get_selected(screen->items[8]);

        if (row >= 0 && row < screen->player_count) {
            s32 id = screen->player_ids[row];

            if (id != -1 && id != g34->account_id) {
                usable = friend_list(buddies) != 0;
            }
        }
        if (!usable) {
            gui_element_set_visible(screen->gui_id_base | 0x4C, 0);
        }
    }
    can_kick = 0;
    kick_id = -1;
    if (screen->focused_item == 8 && is_host() && screen->items[8]->vt->get_count(screen->items[8]) > 0) {
        kick_id = screen->player_ids[screen->items[8]->vt->get_selected(screen->items[8])];
        if (kick_id != -1) {
            can_kick = kick_id != g34->account_id;
        }
    }
    if (can_kick) {
        gui_element_set_text_level(screen->gui_id_base | 0x4D, (char *)text_get(0x351B));
    } else {
        gui_element_set_text_level(screen->gui_id_base | 0x4D, mp_staging_empty_text);
    }
    last = -1;
    for (i = 0; i < 8; i++) {
        if (i < screen->player_count) {
            s32 id = screen->player_ids[i];

            if (is_present(id)) {
                if (last == id) {
                    screen->items[i + 20]->vt->set_state4(screen->items[i + 20], 1, 0);
                } else if (is_ready(screen->player_ids[i])) {
                    s32 link = connection(screen->player_ids[i]);

                    if (link != -1 && voice_player_is_talking(link)) {
                        screen->items[i + 20]->vt->set_color(screen->items[i + 20], 0x706EC8FF);
                    } else {
                        screen->items[i + 20]->vt->set_color(screen->items[i + 20], 0x386EC8FF);
                    }
                    screen->items[i + 20]->vt->set_state4(screen->items[i + 20], 2, 0);
                } else {
                    screen->items[i + 20]->vt->set_state4(screen->items[i + 20], 1, 0);
                }
            } else {
                screen->items[i + 20]->vt->set_state4(screen->items[i + 20], 1, 0);
            }
            last = id;
        } else {
            screen->items[i + 20]->vt->set_state4(screen->items[i + 20], 1, 0);
        }
    }
    leaving = 0;
    {
        s32 first = screen->items[7]->vt->get_scroll(screen->items[7]);
        s32 visible = screen->items[7]->vt->f8C(screen->items[7]);
        s32 total = screen->items[7]->vt->get_count(screen->items[7]);
        s32 id = screen->gui_id_base;

        mp_menu_scrollbar_place(first, visible, total, id | 0x3E, id | 0x3F, id | 0x3D, id | 0x3C, id | 0x3A);
    }
    if (usb_keyboard_events[0] != 0 && screen->f750 == 0) {
        if (usb_keyboard_caps_lock_is_on() != 0) {
            mp_keyboard_select_shift_layout(screen->text_entry);
        } else {
            mp_keyboard_select_base_layout(screen->text_entry);
        }
        screen->f750 = 1;
        screen->items[10]->vt->set_state(screen->items[10], 4, 0);
        screen->items[9]->vt->set_state(screen->items[9], 2, 0);
        screen->focused_item = 10;
    }

    if (screen->focused_item == 10 && screen->f750 != 0 && open_box(ctx) == NULL) {
        ret = type_text(screen, input);
    } else if (input == 5) {
        if (is_host()) {
            if (mp_menu_show_message_box(ctx, text_get(0x30FB), text_get(0x310D), 3, 0, 0, 0.6f, 0) == 1) {
                mp_lobby_disband();
                leaving = 1;
            }
        } else {
            if (mp_menu_show_message_box(ctx, text_get(0x30FD), text_get(0x310E), 0x14, 0, 0, 0.6f, 0) == 4) {
                mp_lobby_leave(1);
                leaving = 1;
            }
        }
        ret = 1;
    } else if (input == 7) {
        if (screen->focused_item == 11) {
            f32 x, y;
            s32 id;

            gui_element_get_position_level(screen->gui_id_base | 0x49, &x, &y);
            id = mp_menu_show_player_picker(ctx, text_get(0xFD0), 0, 0, x, y);
            screen->text_entry->f350 = 0x3F;
            if (id != -1) {
                mp_lobby_send_invite(id);
            }
            ret = 1;
        } else if (screen->focused_item == 15) {
            if (mp_menu_show_message_box(ctx, text_get(0x30FD), text_get(0x310E), 0x14, 0, 0, 0.6f, 0) == 4) {
                mp_lobby_leave(1);
                leaving = 1;
            }
            ret = 1;
        } else if (screen->focused_item == 12) {
            ret = 1;
            mp_menu_play_sound(0x36);
            ctx->next_screen = 0xF;
        } else if (screen->focused_item == 13) {
            ret = 1;
            create_game_menu_reset(ctx->f94);
            mp_menu_play_sound(0x35);
            ctx->next_screen = 0xC;
        } else if (screen->focused_item == 14) {
            if (mp_menu_show_message_box(ctx, text_get(0x30FB), text_get(0x310D), 3, 0, 0, 0.6f, 0) == 1) {
                mp_lobby_disband();
                leaving = 1;
            }
            ret = 1;
        } else if (screen->focused_item == 8) {
            if (screen->items[8]->vt->get_count(screen->items[8]) > 0) {
                s32 n = 0;
                s32 id = screen->player_ids[screen->items[8]->vt->get_selected(screen->items[8])];
                Labels labels;

                {
                    Labels tmp;

                    tmp.s[0] = text_get(0x3427);
                    tmp.s[1] = text_get(0x3429);
                    labels = tmp;
                }
                {
                    s32 list[4];
                    Ids types;
                    char name[0x10];

                    libc_memset(list, 0, 0x10);
                    types = mp_staging_choice_actions_initial;
                    if (id != -1 && id != g34->account_id) {
                        if (friend_list(buddies) != 0) {
                            MpMenuManagerView *c;
                            s32 r;

                            if (is_friend(buddies, id)) {
                                list[n] = labels.s[1];
                                types.s[n] = 1;
                                n++;
                            } else {
                                list[n] = labels.s[0];
                                types.s[n] = 0;
                                n++;
                            }
                            c = mp_menu_manager;
                            r = mp_menu_show_choice_box(c, text_get(0x342B), list, n, 0, 0, 1);
                            if (r != -1) {
                                switch (types.s[r]) {
                                case 0:
                                    if (is_ignored(ignores, id)) {
                                        mp_ignore_remove(ignores, id);
                                    }
                                    if (mp_buddies_add(buddies, id)) {
                                        libc_sprintf(name, mp_staging_message_format, text_get(0xF98));
                                    } else {
                                        libc_sprintf(name, mp_staging_message_format, text_get(0xF99));
                                    }
                                    mp_menu_show_message_box(ctx, (s32)name, (s32)mp_staging_empty_text, 4, 0, 0, 0.6f, 0);
                                    break;
                                case 1: {
                                    char text[0x60];

                                    libc_strncpy(name, screen->items[screen->focused_item]->f18, 0xE);
                                    name[0xE] = 0;
                                    libc_sprintf(text, (char *)text_get(0x1034), name);
                                    if (mp_menu_show_message_box(ctx, (s32)text, text_get(0x1031), 3, 0, 0, 0.6f, 0) == 1) {
                                        mp_buddies_remove(buddies, id);
                                    }
                                    break;
                                }
                                }
                            }
                        }
                    }
                }
                ret = 1;
            }
        } else if (screen->focused_item == 9) {
            screen->f750 = 1;
            screen->items[10]->vt->set_state(screen->items[10], 4, 0);
            screen->items[9]->vt->set_state(screen->items[9], 2, 0);
        }
    } else if (input == 8 && can_kick) {
        char text[0x100];

        libc_sprintf(text, (char *)text_get(0x3111), screen->items[8]->vt->get_selected_text(screen->items[8]));
        if (mp_menu_show_message_box(ctx, text_get(0x3102), (s32)text, 3, 0, 0, 0.6f, 0) == 1) {
            mp_lobby_kick_player(kick_id);
        }
        ret = 1;
    } else if (is_host()) {
        if (screen->focused_item >= 11) {
            if (screen->focused_item < 15) {
                s32 next = screen->focused_item;
                s32 sound = 0;

                if (input == 3) {
                    next--;
                    if (next < 11) {
                        next = 14;
                    }
                    sound = 0x9D;
                } else if (input == 4) {
                    next++;
                    if (next >= 15) {
                        next = 11;
                    }
                    sound = 0x9D;
                } else if (input == 1) {
                    next = 9;
                } else if (input == 2) {
                    next = 8;
                }
                if (next != screen->focused_item) {
                    mp_menu_play_sound(sound);
                    mp_screen_set_selection(screen, next, 0);
                    return 1;
                }
            }
        }
    }

    if (screen->f750 == 0) {
        if (input == 11) {
            s32 row = screen->items[7]->vt->get_selected(screen->items[7]) - 1;
            s32 first = screen->items[7]->vt->get_scroll(screen->items[7]) - 1;

            screen->items[7]->vt->set_selected(screen->items[7], row);
            screen->items[7]->vt->set_scroll(screen->items[7], first);
            screen->items[6]->vt->set_selected(screen->items[6], row);
            screen->items[6]->vt->set_scroll(screen->items[6], first);
        } else if (input == 12) {
            s32 row = screen->items[7]->vt->get_selected(screen->items[7]) + 1;
            s32 first = screen->items[7]->vt->get_scroll(screen->items[7]) + 1;

            screen->items[7]->vt->set_selected(screen->items[7], row);
            screen->items[7]->vt->set_scroll(screen->items[7], first);
            screen->items[6]->vt->set_selected(screen->items[6], row);
            screen->items[6]->vt->set_scroll(screen->items[6], first);
        }
    }
    if (leaving) {
        s32 next = 0x2A;
        s32 done = 0;

        g60->f168 = 0;
        do {
            if (mp_channel_join_game_chat(g60, 0) == 0) {
                if (mp_menu_show_message_box(ctx, text_get(0x2ED6), text_get(0x3633), 0x28, 0, 0, 0.6f, 0) == 0x20) {
                    screen->f752 = 1;
                    next = 0xE;
                    mp_lobby_log_out();
                    done = 1;
                }
            } else {
                done = 1;
            }
        } while (!done);
        ctx->next_screen = next;
    }
    if (ret == 0) {
        ret = mp_screen_input_selected_widget(screen, input);
    }
    return ret;
}
