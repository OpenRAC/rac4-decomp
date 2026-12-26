#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Widget Widget;

typedef struct {
    u8 pad0[0x20];
    s32 (*set_state)(Widget *, s32, s32);
} WidgetVtbl;

struct Widget {
    u8 pad0[0x18];
    char label[0x40];
    WidgetVtbl *vt;
};

typedef struct {
    u8 pad0[0xB0];
    Widget *items[0x60];
    s32 focused_item;
    u8 pad234[0x263 - 0x234];
    u8 f263;
    u8 pad264[0x298 - 0x264];
    u8 f298;
    u8 pad299[0x2B8 - 0x299];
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
    u8 pad8[0x28 - 8];
    Group groups[1];
} BuddyList;

typedef struct {
    u8 f0;
    s32 f4;
    u8 pad8[0x30 - 8];
    Group groups[1];
} IgnoreList;

typedef struct {
    u8 pad0[0x38];
    BuddyList *buddy_list;
    u8 pad3C[0x48 - 0x3C];
    void *room;
    IgnoreList *ignore_list;
} MpSession;

typedef struct {
    char player_names[10][16];
    char clan_tags[10][8];
    u8 fF0[10];
    u8 fFA[10];
    u8 client_indices[10];
    u8 ready_states[10];
    u8 pad118[0x174 - 0x118];
    s32 f174[10];
} MatchSetup;

typedef struct {
    u8 pad0[0x10];
    s32 client_index;
    u8 pad14[0x250 - 0x14];
    u8 f250;
    u8 pad251[0x258 - 0x251];
} OnlineSessionState;

typedef struct {
    u8 pad0[0x40];
    u8 f40;
    u8 pad41[0x1E0 - 0x41];
} Profile;

typedef struct {
    const char *s[7];
} Labels;

typedef struct {
    s32 value;
} Number;

typedef struct {
    s32 s[6];
} Kinds;

extern OnlineSessionState online_session_state;
extern Profile mp_profiles[];
extern Number mp_active_profile_index;
extern MatchSetup *match_setup;
extern void *mp_menu_manager;
extern char mp_lobby_screen_empty_label[];
extern char mp_lobby_menu_message_format[];
extern MpSession *mp_session;
extern Kinds mp_lobby_player_action_kinds_initial;
extern s32 mp_skin_unlock_flags[];

extern void *libc_memset(void *, s32, s32);
extern char *libc_strncpy(char *, char *, s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern const char *text_get(s32);
extern s32 mp_menu_show_message_box(void *, const char *, const char *, s32, s32 (*)(void), s32, f32, s32);
extern s32 mp_menu_show_choice_box(void *, const char *, const char **, s32, s32, s32 (*)(void), s32);
extern s32 mp_menu_show_two_list_screen(void *, s32 *, s32 *, f32, f32, s32, s32, s32, s32, s32, u8, u8, u8, u8, s32 (*)(void));
extern s32 mp_lobby_must_abort(void);
extern void mp_lobby_menu_kick_player(LobbyScreen *, s32);
extern s32 mp_lobby_slot_is_local(LobbyScreen *, s32, s32 *);
extern s32 mp_lobby_menu_row_slot(LobbyScreen *, s32);
extern void mp_lobby_menu_set_unready(LobbyScreen *, s32);
extern s32 mp_lobby_menu_team_limit(LobbyScreen *);
extern void mp_menu_play_sound(s32);
extern s32 mp_buddies_add(BuddyList *, s32);
extern s32 mp_buddies_remove(BuddyList *, s32);
extern s32 mp_room_slot_update(void *, s32, char *, s32, s32, s32, char *);
extern s32 mp_ignore_add(IgnoreList *, s32);
extern void mp_ignore_remove(IgnoreList *, s32);

/* The list of friends that is shown, if any. */
static __inline__ Group *friend_group(BuddyList *p) {
    Group *g = 0;

    if (p->f0 != 0 && p->f4 >= 0) {
        g = &p->groups[p->f4];
    }
    return g;
}

/* The list of ignored players that is shown, if any. */
static __inline__ Group *ignored_group(IgnoreList *p) {
    Group *g = 0;

    if (p->f0 != 0 && p->f4 >= 0) {
        g = &p->groups[p->f4];
    }
    return g;
}

/* Whether a player is a friend. */
static __inline__ s32 is_friend(BuddyList *p, s32 id) {
    s32 found = 0;
    s32 i;
    Group *g = friend_group(p);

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
static __inline__ s32 is_ignored(IgnoreList *p, s32 id) {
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

/* Lets the player choose a look; the full choice is there for teams of two or more. */
static __inline__ s32 choose_look(void *ctx, s32 *first, s32 *second, s32 limit, s32 team, u8 a, u8 b, u8 c, u8 e, u8 d) {
    s32 full = 0;

    if (team != 0) {
        full = limit >= 2;
    }
    return mp_menu_show_two_list_screen(ctx, first, second, 0.0f, 0.0f, 0, limit, full, 1, a, b, e, d, c, mp_lobby_must_abort);
}

/* Handles confirm on the lobby page. On a player row it opens a menu of actions for that player
   (edit look, friend, unfriend, ignore, unignore, remove) and performs the choice; on button
   0x32 it swaps two buttons and sets a flag. */
s32 mp_lobby_menu_select(LobbyScreen *page) {
    s32 ret = 0;
    BuddyList *friends = mp_session->buddy_list;
    IgnoreList *ignored = mp_session->ignore_list;

    if ((u32)(page->focused_item - 10) < 10) {
        Labels labels;
        s32 slot;
        s32 is_local;
        s32 local_index;
        s32 player_id;
        s32 yes = 1;

        ret = yes;
        {
            Labels made;

            made.s[0] = text_get(0x3437);
            made.s[1] = text_get(0x3438);
            made.s[2] = text_get(0x3427);
            made.s[3] = text_get(0x3428);
            made.s[4] = text_get(0x3439);
            made.s[5] = text_get(0x3429);
            made.s[6] = text_get(0x342A);
            labels = made;
        }
        local_index = -1;
        slot = mp_lobby_menu_row_slot(page, page->focused_item - 10);
        is_local = mp_lobby_slot_is_local(page, slot, &local_index);
        if (is_local != 0 && local_index > 0) {
            return 1;
        }
        player_id = match_setup->f174[slot];
        if (player_id != -1 || is_local != 0) {
            const char *choices[6];
            Kinds kinds;
            char name[0x10];
            char text[0x60];
            s32 has_friend;
            s32 has_ignored;
            s32 choice_count = 0;
            void *ctx;
            s32 choice;

            libc_memset(choices, 0, 0x18);
            kinds = mp_lobby_player_action_kinds_initial;
            if (is_local) {
                has_friend = 0;
            } else {
                has_friend = is_friend(friends, player_id);
            }
            if (is_local) {
                has_ignored = 0;
            } else {
                has_ignored = is_ignored(ignored, player_id);
            }
            if (match_setup->client_indices[slot] == online_session_state.client_index) {
                choices[choice_count] = labels.s[0];
                kinds.s[choice_count] = 0;
                choice_count++;
            }
            if (match_setup->client_indices[slot] != online_session_state.client_index) {
                if (has_friend) {
                    choices[choice_count] = labels.s[5];
                    kinds.s[choice_count] = 5;
                    choice_count++;
                } else {
                    choices[choice_count] = labels.s[2];
                    kinds.s[choice_count] = 2;
                    choice_count++;
                }
                if (has_ignored) {
                    choices[choice_count] = labels.s[6];
                    kinds.s[choice_count] = 6;
                    choice_count++;
                } else {
                    choices[choice_count] = labels.s[3];
                    kinds.s[choice_count] = 3;
                    choice_count++;
                }
                if (online_session_state.f250 != 0) {
                    choices[choice_count] = labels.s[4];
                    kinds.s[choice_count] = 4;
                    choice_count++;
                }
            }
            if (choice_count == 0) {
                return 1;
            }
            ctx = mp_menu_manager;
            choice = mp_menu_show_choice_box(ctx, text_get(0x343A), choices, choice_count, 0, mp_lobby_must_abort, 1);
            if (choice != -1) {
                switch (kinds.s[choice]) {
                case 0: {
                    s32 place;
                    s32 first;
                    s32 second;
                    s32 team;
                    s32 limit;
                    s32 flags;

                    if (match_setup->ready_states[slot] >= 6) {
                        mp_lobby_menu_set_unready(page, slot);
                    }
                    team = 0;
                    if (page->f263 != 0) {
                        team = page->f298 == 0;
                    }
                    limit = mp_lobby_menu_team_limit(page);
                    place = -1;
                    mp_lobby_slot_is_local(page, slot, &place);
                    flags = (mp_profiles + mp_active_profile_index.value)->f40;
                    second = match_setup->fF0[slot];
                    first = match_setup->fFA[slot];
                    if (choose_look(mp_menu_manager, &first, &second, limit, team, (flags & mp_skin_unlock_flags[0]) != 0,
                                    (flags & mp_skin_unlock_flags[1]) != 0, (flags & mp_skin_unlock_flags[2]) != 0,
                                    (flags & mp_skin_unlock_flags[4]) != 0, (flags & mp_skin_unlock_flags[3]) != 0)) {
                        mp_room_slot_update(mp_session->room, slot, match_setup->player_names[slot], second, first,
                                          match_setup->ready_states[slot], match_setup->clan_tags[slot]);
                    }
                    break;
                }
                case 2:
                    if (has_ignored) {
                        mp_ignore_remove(ignored, player_id);
                    }
                    if (mp_buddies_add(friends, player_id)) {
                        libc_sprintf(name, mp_lobby_menu_message_format, text_get(0xF98));
                    } else {
                        libc_sprintf(name, mp_lobby_menu_message_format, text_get(0xF99));
                    }
                    mp_menu_show_message_box(mp_menu_manager, name, mp_lobby_screen_empty_label, 4, mp_lobby_must_abort, 0, 0.6f, 0);
                    return 1;
                case 5: {
                    void *ctx;

                    libc_strncpy(name, page->items[page->focused_item]->label, 0xE);
                    name[0xE] = 0;
                    libc_sprintf(text, text_get(0x1034), name);
                    ctx = mp_menu_manager;
                    if (mp_menu_show_message_box(ctx, text, text_get(0x1031), 3, mp_lobby_must_abort, 0, 0.6f, 0) == 1) {
                        mp_buddies_remove(mp_session->buddy_list, player_id);
                    }
                    return 1;
                }
                case 3:
                    if (has_friend) {
                        mp_buddies_remove(friends, player_id);
                    }
                    if (mp_ignore_add(ignored, player_id)) {
                        libc_sprintf(name, mp_lobby_menu_message_format, text_get(0xF9E));
                    } else {
                        libc_sprintf(name, mp_lobby_menu_message_format, text_get(0xF9F));
                    }
                    mp_menu_show_message_box(mp_menu_manager, name, mp_lobby_screen_empty_label, 4, mp_lobby_must_abort, 0, 0.6f, 0);
                    return 1;
                case 6: {
                    void *ctx;

                    libc_strncpy(name, page->items[page->focused_item]->label, 0xE);
                    name[0xE] = 0;
                    libc_sprintf(text, text_get(0x1034), name);
                    ctx = mp_menu_manager;
                    if (mp_menu_show_message_box(ctx, text, text_get(0x1031), 3, mp_lobby_must_abort, 0, 0.6f, 0) == yes) {
                        mp_ignore_remove(mp_session->ignore_list, player_id);
                    }
                    return 1;
                }
                case 4:
                    mp_lobby_menu_kick_player(page, slot);
                    break;
                }
            }
        }
    } else if (page->focused_item == 0x32) {
        mp_menu_play_sound(0x93);
        page->is_typing = 1;
        page->items[51]->vt->set_state(page->items[51], 4, 0);
        page->items[50]->vt->set_state(page->items[50], 2, 0);
    }
    return ret;
}
