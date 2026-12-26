#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Item Item;
typedef struct {
    u8 _p0[0x18];
    s32 (*f18)(Item *, s32);
    u8 _p1C[4];
    s32 (*set_state)(Item *, s32, s32);
    void (*notify_state)(Item *, s32, s32);
    u8 _p28[0x44 - 0x28];
    s32 (*get_id_base)(Item *);
    u8 _p48[0x88 - 0x48];
    void (*set_first_visible)(Item *, s32);
    s32 (*get_visible_rows)(Item *);
    s32 (*get_first_visible)(Item *);
    s32 (*get_item_count)(Item *);
    u8 _p98[0xA4 - 0x98];
    void (*set_selected)(Item *, s32);
    s32 (*get_selected)(Item *);
    u8 _pAC[0xE8 - 0xAC];
    void (*set_text)(Item *, char *);
} WidgetMethods;
struct Item {
    u8 _p0[0x18];
    char name[0x40];
    WidgetMethods *vt;
    u8 _p5C[0x284 - 0x5C];
    char typed_text[0x35C - 0x284];
    u8 f35C;
};

typedef struct {
    u8 _p0[0x5C];
    char message_text[0xB0 - 0x5C];
    Item *items[0x60];
    s32 focused_item;
    u8 _p234[0x238 - 0x234];
    u32 f238;
    u8 _p23C[0x240 - 0x23C];
    s32 gui_id_base;
    u8 _p244[0x26C - 0x244];
    s32 player_count;
    s32 player_ids[0x980];
    Item *text_entry;
    u8 _p2874[0x2880 - 0x2874];
    u8 typing;
    u8 _p2881;
    u8 f2882;
} ChatScreen;

typedef struct {
    u8 _p0[0x1C];
    s32 player_id;
} PlayerEntry;

typedef struct {
    s32 f0;
    s32 count;
    PlayerEntry **list;
} PlayerGroup;

typedef struct {
    u8 f0;
    s32 front_group;
    u8 _p8[0x28 - 8];
    PlayerGroup groups[1];
} FriendList;

typedef struct {
    u8 f0;
    s32 front_group;
    u8 _p8[0x30 - 8];
    PlayerGroup groups[1];
} IgnoreList;

typedef struct {
    s32 player_id;
} LocalPlayer;

typedef struct {
    u8 _p0[0x168];
    u8 f168;
} Obj60;

typedef struct {
    u8 _p0[0x34];
    LocalPlayer *local_player;
    FriendList *friends;
    u8 _p3C[0x4C - 0x3C];
    IgnoreList *ignores;
    u8 _p50[0x60 - 0x50];
    Obj60 *f60;
} MpSession;

typedef struct {
    u8 _p0[0xA8];
    u8 fA8;
} PopupScreen;

typedef struct {
    u8 _p0[0x108];
    PopupScreen *popup;
    u8 _p10C[0x118 - 0x10C];
    s32 next_screen;
} MpMenuManager;

typedef struct {
    s32 s[4];
} Ids;

extern MpMenuManager *mp_menu_manager;
extern char D_00220F98[];
extern Ids mp_chat_choice_actions_initial;
extern char mp_chat_name_format[];
extern MpSession *mp_session_pal;
extern s32 usb_keyboard_events[];

extern void *libc_memset(void *, s32, s32);
extern void libc_strcpy(char *, char *);
extern s32 libc_strlen(char *);
extern char *libc_strncpy(char *, char *, s32);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 text_get(s32);
extern s32 usb_keyboard_caps_lock_is_on(void);
extern void mp_lobby_log_out(void);
extern s32 mp_chat_send_message(char *, s32, s32);
extern s32 mp_menu_show_message_box_pal(void *, s32, s32, s32, s32, s32, f32, s32);
extern s32 mp_menu_show_choice_box_pal(void *, s32, s32 *, s32, s32, s32, s32);
extern s32 mp_screen_input_selected_widget(ChatScreen *, s32);
extern void mp_screen_set_hint(ChatScreen *, u32);
extern void mp_screen_trim_widget_text(ChatScreen *, s32, s32);
extern void mp_chat_screen_refresh_messages(ChatScreen *);
extern void mp_chat_screen_refresh_players(ChatScreen *);
extern s16 mp_keyboard_is_submitted(Item *);
extern char *mp_keyboard_get_trimmed_text(Item *);
extern void mp_keyboard_clear(Item *);
extern void mp_keyboard_select_shift_layout(Item *);
extern void mp_keyboard_select_base_layout(Item *);
extern void mp_menu_scrollbar_place(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 mp_buddies_add(FriendList *, s32);
extern s32 mp_buddies_remove(FriendList *, s32);
extern s32 mp_ignore_add(IgnoreList *, s32);
extern s32 func_L00_007766E8__pal(IgnoreList *, s32);
extern s32 mp_channel_join_game_chat(Obj60 *, s32);

/* The open message box, if there is one. */
static inline PopupScreen *open_box(MpMenuManager *ctx) {
    PopupScreen *box = ctx->popup;
    PopupScreen *open = NULL;

    if (box != NULL) {
        open = (box->fA8 ^ 1) ? NULL : box;
    }
    return open;
}

/* The selected list of friends. */
static inline PlayerGroup *friend_list(FriendList *p) {
    PlayerGroup *g = 0;
    if (p->f0 != 0 && p->front_group >= 0) {
        g = &p->groups[p->front_group];
    }
    return g;
}

/* The selected list of ignored players. */
static inline PlayerGroup *ignore_list(IgnoreList *p) {
    PlayerGroup *g = 0;
    if (p->f0 != 0 && p->front_group >= 0) {
        g = &p->groups[p->front_group];
    }
    return g;
}

/* Whether a player is a friend. */
static inline u8 is_friend(FriendList *p, s32 id) {
    s32 found = 0;
    s32 i;
    PlayerGroup *g = friend_list(p);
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

/* Whether a player is ignored. */
static inline u8 is_ignored(IgnoreList *p, s32 id) {
    s32 found = 0;
    s32 i;
    PlayerGroup *g = ignore_list(p);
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

/* Passes a message to the text entry, which it closes when the entry is left or the text is sent. */
static inline s32 type_text(ChatScreen *s, s32 msg) {
    if (msg == 5) {
        s->typing = 0;
        s->items[10]->vt->set_state(s->items[10], 2, 0);
        s->items[9]->vt->set_state(s->items[9], 4, 0);
        s->focused_item = 9;
        mp_screen_set_hint(s, s->items[9]->vt->get_id_base(s->items[9]));
        mp_keyboard_clear(s->text_entry);
        s->items[9]->vt->set_text(s->items[9], D_00220F98);
    } else {
        s32 used = s->text_entry->vt->f18(s->text_entry, msg);

        if (used == 0 && mp_keyboard_is_submitted(s->text_entry) != 0) {
            s->items[9]->vt->set_text(s->items[9], D_00220F98);
            if (libc_strlen(mp_keyboard_get_trimmed_text(s->text_entry)) != 0) {
                mp_chat_send_message(mp_keyboard_get_trimmed_text(s->text_entry), 0, -1);
            }
            s->typing = 0;
            s->items[10]->vt->set_state(s->items[10], 2, 0);
            s->items[9]->vt->set_state(s->items[9], 4, 0);
            s->focused_item = 9;
            mp_screen_set_hint(s, s->items[9]->vt->get_id_base(s->items[9]));
            mp_keyboard_clear(s->text_entry);

        } else {
            if (s->text_entry->f35C != 0 || (used != 0 && msg != 1 && msg != 2 && msg != 3 && msg != 4)) {
                libc_strcpy(s->message_text, s->text_entry->typed_text);
                s->items[9]->vt->set_text(s->items[9], s->message_text);
                mp_screen_trim_widget_text(s, 9, s->gui_id_base | 4);
            }
        }
    }
    return 1;
}

/* Handles the chat screen for one input: text entry and sending, the menu on a selected player
   to add or remove them as friend or ignored, log scrolling, and leaving. Returns nonzero when
   the input is consumed. */
s32 mp_chat_screen_update(ChatScreen *screen, s32 input) {
    MpMenuManager *ctx;
    s32 ret;
    MpSession *g;
    LocalPlayer *g34;
    Obj60 *g60;
    FriendList *friends;
    IgnoreList *ignores;
    s32 leave;

    if (open_box(mp_menu_manager) != NULL) {
        screen->focused_item = -1;
        screen->f238 = 0xFFFFFFFF;
    }
    ret = 0;
    ctx = mp_menu_manager;
    if (screen->f2882 != 0) {
        if (open_box(ctx) == NULL) {
            screen->f2882 = 0;
            ctx->next_screen = 0x1B;
            return 1;
        }
    }
    g = mp_session_pal;
    g34 = g->local_player;
    friends = g->friends;
    ignores = g->ignores;
    g60 = g->f60;
    mp_chat_screen_refresh_messages(screen);
    mp_chat_screen_refresh_players(screen);
    screen->items[12]->vt->notify_state(screen->items[12], 2, 0);
    if (screen->focused_item == 8) {
        s32 usable = 0;
        s32 row = screen->items[8]->vt->get_selected(screen->items[8]);

        if (row >= 0 && row < screen->player_count) {
            s32 id = screen->player_ids[row];

            if (id != -1 && id != g34->player_id) {
                if (friend_list(friends) != 0 || ignore_list(ignores) != 0) {
                    usable = 1;
                }
            }
        }
        if (!usable) {
            screen->items[12]->vt->notify_state(screen->items[12], 1, 0);
        }
    }
    leave = 0;
    {
        s32 first = screen->items[7]->vt->get_first_visible(screen->items[7]);
        s32 visible = screen->items[7]->vt->get_visible_rows(screen->items[7]);
        s32 total = screen->items[7]->vt->get_item_count(screen->items[7]);
        s32 id = screen->gui_id_base;

        mp_menu_scrollbar_place(first, visible, total, id | 0x1E, id | 0x1F, id | 0x1D, id | 0x1C, id | 0x1A);
    }
    {
        s32 first = screen->items[8]->vt->get_first_visible(screen->items[8]);
        s32 visible = screen->items[8]->vt->get_visible_rows(screen->items[8]);
        s32 total = screen->items[8]->vt->get_item_count(screen->items[8]);
        s32 id = screen->gui_id_base;

        mp_menu_scrollbar_place(first, visible, total, id | 0xB, id | 0xC, id | 0xA, id | 9, id | 7);
    }
    if (usb_keyboard_events[0] != 0 && screen->typing == 0) {
        if (usb_keyboard_caps_lock_is_on() != 0) {
            mp_keyboard_select_shift_layout(screen->text_entry);
        } else {
            mp_keyboard_select_base_layout(screen->text_entry);
        }
        screen->typing = 1;
        screen->items[10]->vt->set_state(screen->items[10], 4, 0);
        screen->items[9]->vt->set_state(screen->items[9], 2, 0);
        screen->focused_item = 10;
    }

    if (screen->focused_item == 10 && screen->typing == 1 && open_box(ctx) == NULL) {
        ret = type_text(screen, input);
    } else if (input == 5) {
        leave = 1;
        ret = 1;
    } else if (input == 7) {
        if (screen->focused_item == 8) {
            if (screen->items[8]->vt->get_item_count(screen->items[8]) > 0) {
                s32 n = 0;
                s32 id = screen->player_ids[screen->items[8]->vt->get_selected(screen->items[8])];
                Ids labels;

                {
                    Ids tmp;

                    tmp.s[0] = text_get(0x3427);
                    tmp.s[1] = text_get(0x3428);
                    tmp.s[2] = text_get(0x3429);
                    tmp.s[3] = text_get(0x342A);
                    labels = tmp;
                }
                {
                    s32 list[4];
                    Ids types;
                    char name[0x10];

                    libc_memset(list, 0, 0x10);
                    types = mp_chat_choice_actions_initial;
                    if (id != -1 && id != g34->player_id) {
                        s32 friend = 0;
                        s32 ignored = 0;

                        if (friend_list(friends) != 0) {
                            if (is_friend(friends, id)) {
                                list[n] = labels.s[2];
                                types.s[n] = 2;
                                friend = 1;
                                n++;
                            } else {
                                list[n] = labels.s[0];
                                types.s[n] = 0;
                                n++;
                            }
                        }
                        if (ignore_list(ignores) != 0) {
                            if (is_ignored(ignores, id)) {
                                list[n] = labels.s[3];
                                types.s[n] = 3;
                                n++;
                                ignored = 1;
                            } else {
                                list[n] = labels.s[1];
                                types.s[n] = 1;
                                n++;
                            }
                        }
                        if (n > 0) {
                            MpMenuManager *c = mp_menu_manager;
                            s32 r = mp_menu_show_choice_box_pal(c, text_get(0x342B), list, n, 0, 0, 1);

                            if (r != -1) {
                                switch (types.s[r]) {
                                case 0:
                                    if (ignored) {
                                        func_L00_007766E8__pal(ignores, id);
                                    }
                                    if (mp_buddies_add(friends, id)) {
                                        libc_sprintf(name, mp_chat_name_format, text_get(0xF98));
                                    } else {
                                        libc_sprintf(name, mp_chat_name_format, text_get(0xF99));
                                    }
                                    mp_menu_show_message_box_pal(ctx, (s32)name, (s32)D_00220F98, 4, 0, 0, 0.6f, 0);
                                    break;
                                case 2: {
                                    char text[0x60];

                                    libc_strncpy(name, screen->items[screen->focused_item]->name, 0xE);
                                    name[0xE] = 0;
                                    libc_sprintf(text, (char *)text_get(0x1034), name);
                                    if (mp_menu_show_message_box_pal(ctx, (s32)text, text_get(0x1031), 3, 0, 0, 0.6f, 0) == 1) {
                                        mp_buddies_remove(friends, id);
                                    }
                                    break;
                                }
                                case 1:
                                    if (friend) {
                                        mp_buddies_remove(friends, id);
                                    }
                                    if (mp_ignore_add(ignores, id)) {
                                        libc_sprintf(name, mp_chat_name_format, text_get(0xF9E));
                                    } else {
                                        libc_sprintf(name, mp_chat_name_format, text_get(0xF9F));
                                    }
                                    mp_menu_show_message_box_pal(ctx, (s32)name, (s32)D_00220F98, 4, 0, 0, 0.6f, 0);
                                    break;
                                case 3: {
                                    char text[0xA0];

                                    libc_strncpy(name, screen->items[screen->focused_item]->name, 0xE);
                                    name[0xE] = 0;
                                    libc_sprintf(text, (char *)text_get(0x1034), name);
                                    if (mp_menu_show_message_box_pal(ctx, (s32)text, text_get(0x1031), 3, 0, 0, 0.6f, 0) == 1) {
                                        func_L00_007766E8__pal(ignores, id);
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
            screen->typing = 1;
            screen->items[10]->vt->set_state(screen->items[10], 4, 0);
            screen->items[9]->vt->set_state(screen->items[9], 2, 0);
        }
    }

    if (screen->typing == 0) {
        if (input == 11) {
            s32 row = screen->items[7]->vt->get_selected(screen->items[7]) - 1;
            s32 first = screen->items[7]->vt->get_first_visible(screen->items[7]) - 1;

            screen->items[7]->vt->set_selected(screen->items[7], row);
            screen->items[7]->vt->set_first_visible(screen->items[7], first);
            screen->items[6]->vt->set_selected(screen->items[6], row);
            screen->items[6]->vt->set_first_visible(screen->items[6], first);
        } else if (input == 12) {
            s32 row = screen->items[7]->vt->get_selected(screen->items[7]) + 1;
            s32 first = screen->items[7]->vt->get_first_visible(screen->items[7]) + 1;

            screen->items[7]->vt->set_selected(screen->items[7], row);
            screen->items[7]->vt->set_first_visible(screen->items[7], first);
            screen->items[6]->vt->set_selected(screen->items[6], row);
            screen->items[6]->vt->set_first_visible(screen->items[6], first);
        }
    }
    if (screen->focused_item != -1) {
        mp_screen_set_hint(screen, screen->items[screen->focused_item]->vt->get_id_base(screen->items[screen->focused_item]));
    } else {
        mp_screen_set_hint(screen, -1);
    }
    if (leave) {
        s32 done = 0;
        s32 saved;

        g60->f168 = 0;
        do {
            saved = mp_channel_join_game_chat(g60, 0);
            if (saved == 0) {
                if (mp_menu_show_message_box_pal(ctx, text_get(0x2ED6), text_get(0x3770), 0x28, 0, 0, 0.6f, 0) == 0x20) {
                    mp_lobby_log_out();
                    done = 1;
                }
            } else {
                done = 1;
            }
        } while (!done);
        if (saved) {
            ctx->next_screen = 0x2A;
        } else {
            ctx->next_screen = 0xE;
        }
    }
    if (ret == 0) {
        ret = mp_screen_input_selected_widget(screen, input);
    }
    return ret;
}
