#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct ListWidgetVtable {
    u8 pad0[0x24];
    void (*set_state4)(void *, s32, s32);
    u8 pad28[0x44 - 0x28];
    s32 (*get_hint)(void *);
    u8 pad48[0x8C - 0x48];
    s32 (*f8C)(void *);
    s32 (*get_scroll)(void *);
    s32 (*get_count)(void *);
    u8 pad98[0xA4 - 0x98];
    void (*set_selected)(void *, s32);
    s32 (*get_selected)(void *);
    u8 padAC[0xB4 - 0xAC];
    char *(*get_selected_text)(void *);
} ListWidgetVtable;

typedef struct {
    u8 pad0[0x58];
    ListWidgetVtable *vt;
} Elem;

typedef struct {
    u8 pad0[0xB0];
    Elem *fB0[4];
    Elem *list_widget;
    u8 padC4[0x104 - 0xC4];
    Elem *f104;
    u8 pad108[0x230 - 0x108];
    s32 focused_item;
    u8 pad234[0x240 - 0x234];
    s32 gui_id_base;
    u8 pad244[0x268 - 0x244];
    s32 account_ids[1];
} IgnoreMenu;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
} Entry;

typedef struct {
    u8 pad0[0x1C];
    s32 account_id;
} IgnoreListPlayer;

typedef struct {
    s32 x0;
    s32 count;
    IgnoreListPlayer **entries;
} PlayerListPage;

typedef struct {
    u8 enabled;
    s32 front_index;
    u8 pad8[0x28];
    PlayerListPage pages[1];
} IgnoreListPages;

typedef struct {
    u8 enabled;
    s32 front_index;
    u8 pad8[0x20];
    PlayerListPage pages[1];
} BuddyListPages;

typedef struct {
    u8 pad0[0x34];
    s32 *account;
    BuddyListPages *buddy_list;
    u8 pad3C[0x10];
    IgnoreListPages *ignore_list;
    u8 pad50[0xC];
    void *f5C;
} IgnoreMenuSession;

typedef struct {
    u8 pad0[0xD8];
    void *details_screen;
    u8 padDC[0x118 - 0xDC];
    s32 next_screen;
    s32 f11C;
} MpMenuManagerView;

extern IgnoreMenuSession *mp_session;
extern MpMenuManagerView *mp_menu_manager;
extern char ignore_menu_message_format[];

extern void libc_sprintf(char *, const char *, ...);
extern s32 libc_strlen(char *);
extern const char *text_get(s32);
extern void ignore_menu_refresh_list(IgnoreMenu *);
extern void ignore_menu_show_player_details(IgnoreMenu *);
extern void mp_menu_scrollbar_place(s32, s32, s32, s32, s32, s32, s32, s32);
extern void mp_screen_set_hint(IgnoreMenu *, u32);
extern s32 mp_screen_input_selected_widget(IgnoreMenu *, s32);
extern s32 mp_menu_show_message_box(void *, const char *, const char *, s32, s32, s32, s32, f32);
extern s32 mp_menu_show_text_entry(void *, const char *, char *, s32, s32, s32, s32, s32, s32);
extern void mp_player_details_set_player(void *, s32, u8);
extern s32 mp_menu_play_sound(s32);
extern Entry *mp_player_lookup_account_by_name(void *, char *);
extern s32 mp_ignore_add(IgnoreListPages *, s32);
extern void mp_buddies_remove(BuddyListPages *, s32);
extern s32 mp_ignore_remove(IgnoreListPages *, s32);

/* Returns the current ignore list, or 0 when there is none. */
static inline PlayerListPage *current_team(IgnoreListPages *teams) {
    PlayerListPage *team = 0;

    if (teams->enabled != 0 && teams->front_index >= 0) {
        team = &teams->pages[teams->front_index];
    }
    return team;
}

/* Returns the current buddy list, or 0 when there is none. */
static inline PlayerListPage *current_group(BuddyListPages *friends) {
    PlayerListPage *team = 0;

    if (friends->enabled != 0 && friends->front_index >= 0) {
        team = &friends->pages[friends->front_index];
    }
    return team;
}

/* Returns 1 when the player id is in the current ignore list. */
static inline u8 is_in_team(IgnoreListPages *list, s32 id) {
    s32 found = 0;
    PlayerListPage *team = current_team(list);
    s32 i;

    if (team != 0) {
        for (i = 0; i < team->count; i++) {
            if (team->entries[i]->account_id == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Returns 1 when the player id is in the current buddy list. */
static inline u8 is_in_group(BuddyListPages *list, s32 id) {
    s32 found = 0;
    PlayerListPage *team = current_group(list);
    s32 i;

    if (team != 0) {
        for (i = 0; i < team->count; i++) {
            if (team->entries[i]->account_id == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Handles a message for the ignore list screen: adds a typed player name to the ignore list,
   opens a listed player or removes one. Returns 1 when the message is consumed. */
s32 ignore_menu_handle_message(IgnoreMenu *o, s32 message) {
    char name[0x10];
    char msg[0x70];
    IgnoreMenuSession *session = mp_session;
    s32 *self = session->account;
    BuddyListPages *buddies = session->buddy_list;
    IgnoreListPages *ignored = session->ignore_list;
    void *list = session->f5C;
    MpMenuManagerView *menu = mp_menu_manager;
    s32 i;
    s32 id;
    Entry *p;

    ignore_menu_refresh_list(o);
    {
        s32 a;
        s32 b;
        s32 c;
        s32 fl;

        a = o->list_widget->vt->get_scroll(o->list_widget);
        b = o->list_widget->vt->f8C(o->list_widget);
        c = o->list_widget->vt->get_count(o->list_widget);
        fl = o->gui_id_base;
        mp_menu_scrollbar_place(a, b, c, fl | 0x23, fl | 0x24, fl | 0x22, fl | 0x21, fl | 0x1F);
    }
    if (o->list_widget->vt->get_count(o->list_widget) > 0) {
        o->list_widget->vt->set_state4(o->list_widget, 4, 0);
        i = o->focused_item;
        if (i != -1) {
            mp_screen_set_hint(o, o->fB0[i]->vt->get_hint(o->fB0[i]));
        } else {
            mp_screen_set_hint(o, -1);
        }
        ignore_menu_show_player_details(o);
    } else {
        o->list_widget->vt->set_state4(o->list_widget, 3, 0);
    }
    if (mp_screen_input_selected_widget(o, message) == 1) {
        return 1;
    }
    if (o->focused_item == 4) {
        o->f104->vt->set_state4(o->f104, 2, 0);
    } else {
        o->f104->vt->set_state4(o->f104, 1, 0);
    }
    if (message == 7) {
        switch (o->focused_item) {
        case 4:
            i = o->list_widget->vt->get_selected(o->list_widget);
            if (i != -1) {
                mp_player_details_set_player(menu->details_screen, o->account_ids[i], 1);
                mp_menu_play_sound(0x45);
                menu->next_screen = 0x1D;
                return 1;
            }
            break;
        case 5:
            {
                PlayerListPage *team = current_team(ignored);

                if (team->count >= 26) {
                    mp_menu_show_message_box(menu, text_get(0x18D3), "", 4, 0, 0, 0, 0.6f);
                    return 1;
                }
            }
            name[0] = 0;
            if (mp_menu_show_text_entry(menu, text_get(0xF90), name, 0, 0xF, 1, 0, 0, 1) == 2) {
                break;
            }
            if (libc_strlen(name) == 0) {
                break;
            }
            p = mp_player_lookup_account_by_name(list, name);
            if (p != 0 && p->f18 >= 0) {
                if (p->f18 != *self) {
                    if (!is_in_team(ignored, p->f18)) {
                        s32 id = p->f18;

                        if (is_in_group(buddies, id)) {
                            mp_buddies_remove(buddies, id);
                        }
                        if (mp_ignore_add(ignored, p->f18) != 0) {
                            libc_sprintf(msg, ignore_menu_message_format, text_get(0xF9E));
                        } else {
                            libc_sprintf(msg, ignore_menu_message_format, text_get(0xF9F));
                        }
                        mp_menu_show_message_box(menu, "", msg, 4, 0, 0, 0, 0.6f);
                    } else {
                        mp_menu_show_message_box(menu, "", text_get(0x128F), 4, 0, 0, 0, 0.6f);
                    }
                } else {
                    mp_menu_show_message_box(menu, "", text_get(0x3771), 4, 0, 0, 0, 0.6f);
                }
            } else {
                libc_sprintf(msg, text_get(0x1175), name);
                mp_menu_show_message_box(menu, "", msg, 4, 0, 0, 0, 0.6f);
            }
            return 1;
        case 6:
            mp_menu_play_sound(0x42);
            menu->f11C = 3;
            return 1;
        case 7:
            mp_menu_play_sound(0x43);
            menu->f11C = 0x20;
            return 1;
        }
    }
    if (message == 8 && o->focused_item == 4) {
        i = o->list_widget->vt->get_selected(o->list_widget);
        if (i != -1) {
            id = o->account_ids[i];
            if (id >= 0) {
                const char *format = text_get(0x1034);

                libc_sprintf(name, format, o->list_widget->vt->get_selected_text(o->list_widget));
                if (mp_menu_show_message_box(menu, name, text_get(0x1031), 3, 0, 0, 0, 0.6f) == 1) {
                    if (mp_ignore_remove(mp_session->ignore_list, id) != 0) {
                        o->list_widget->vt->set_selected(o->list_widget, 0);
                    }
                }
            }
        }
        return 1;
    }
    i = o->focused_item;
    if (i != -1) {
        mp_screen_set_hint(o, o->fB0[i]->vt->get_hint(o->fB0[i]));
    } else {
        mp_screen_set_hint(o, -1);
    }
    return 0;
}
