#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Item Item;

typedef struct Methods {
    u8 pad0[0x24];
    void (*setState)(Item *, s32, s32);
    u8 pad28[0x1C];
    u32 (*hint)(Item *);
} Methods;

struct Item {
    u8 pad0[0x58];
    Methods *methods;
};

typedef struct Screen {
    u8 pad0[0xB0];
    Item *items[(0x230 - 0xB0) / 4];
    s32 focus;
    u8 pad234[0x2C];
    s32 player;
    u8 pad264[9];
    u8 refreshStats;
    u8 refreshAccount;
    char name[0xF];
    u8 clanPending;
    u8 pad27F[0xD];
    u8 refreshClan;
} Screen;

typedef struct PlayerList {
    s32 f0;
    s32 count;
    void *players;
} PlayerList;

typedef struct Friends {
    u8 ready;
    u8 pad1[3];
    s32 selected;
    u8 pad8[0x20];
    PlayerList lists[1];
} Friends;

typedef struct Ignored {
    u8 ready;
    u8 pad1[3];
    s32 selected;
    u8 pad8[0x28];
    PlayerList lists[1];
} Ignored;

typedef struct Clan {
    s32 id;
    char name[0x2C];
    u8 leads;
} Clan;

typedef struct Account {
    u8 pad0[0x40];
    s32 online;
} Account;

typedef struct Session {
    u8 pad0[0x38];
    Friends *friends;
    Clan *clan;
    u8 pad40[0xC];
    Ignored *ignored;
    u8 pad50[0xC];
    void *accounts;
} Session;

extern void *mp_menu_manager;
extern Session *mp_session;
s32 mp_player_details_refresh_ticks = 0;
extern char mp_player_details_empty_label[];
extern char mp_player_details_blank_message[];

extern char *text_get(s32);
extern void *libc_memset(void *, s32, s32);
extern s32 libc_strlen(char *);
extern s32 libc_sprintf(char *, char *, ...);
extern void mp_clan_send_disband_message_from_details(s32);
extern s32 mp_menu_show_message_box(void *, char *, char *, s32, s32, s32, s32, f32);
extern s32 mp_menu_show_text_entry(void *, char *, char *, s32, s32, s32, s32, s32, s32);
extern s32 mp_screen_input_selected_widget(Screen *, s32);
extern void mp_screen_set_hint(Screen *, u32);
extern void mp_player_details_refresh(Screen *);
extern void mp_player_details_refresh_buddy_buttons(Screen *);
extern void mp_player_details_refresh_ignore_buttons(Screen *);
extern void mp_player_details_refresh_clan(Screen *);
extern void mp_private_message_send(s32, char *);
extern void mp_menu_play_sound(s32);
extern s32 mp_buddies_add(Friends *, s32);
extern s32 mp_buddies_remove(Friends *, s32);
extern s32 mp_clan_refresh(Clan *, s32);
extern s32 mp_clan_invite(Clan *, s32, char *);
extern s64 mp_clan_revoke_invite(Clan *, s32);
extern s32 mp_clan_remove_member(Clan *, s32);
extern s32 mp_ignore_add(Ignored *, s32);
extern s32 mp_ignore_remove(Ignored *, s32);
extern Account *mp_player_lookup_account_info(void *, s32);

/* Whether a player is known and online. */
static __inline__ u8 is_online(void *accounts, s32 id) {
    Account *account = mp_player_lookup_account_info(accounts, id);
    u8 online;

    return online = account != 0 && account->online != 0;
}

/* Handles a button on the page of another player: a message, friends, ignored players and the clan. Returns 1 when the event is used up. */
s32 mp_player_details_input(Screen *screen, s32 event) {
    char message[0x180];
    char text[0x100];
    void *view = mp_menu_manager;
    Friends *friends = mp_session->friends;
    Clan *clan = mp_session->clan;
    Ignored *ignored = mp_session->ignored;
    void *accounts = mp_session->accounts;
    PlayerList *list;
    void *menu;
    s32 answer;

    if (mp_screen_input_selected_widget(screen, event)) {
        return 1;
    }
    if ((mp_player_details_refresh_ticks++ & 0x3F) == 0) {
        mp_player_details_refresh_buddy_buttons(screen);
        mp_player_details_refresh_ignore_buttons(screen);
        mp_player_details_refresh_clan(screen);
        mp_player_details_refresh(screen);
    }
    if ((mp_player_details_refresh_ticks & 0x1FF) == 0) {
        screen->refreshAccount = 1;
        screen->refreshClan = 1;
    }
    if (event == 6) {
        mp_menu_play_sound(0x9C);
        mp_clan_refresh(mp_session->clan, 0);
        screen->refreshClan = 1;
        screen->refreshAccount = 1;
        screen->refreshStats = 1;
    } else if (event == 7) {
        switch (screen->focus) {
        case 18:
            libc_memset(message, 0, sizeof(message));
            menu = mp_menu_manager;
            if (mp_menu_show_text_entry(menu, text_get(0xFE1), message, 0, 0x2F, 0, 0, 0, 1) == 2 || libc_strlen(message) == 0) {
                return 1;
            }
            if (is_online(accounts, screen->player)) {
                mp_private_message_send(screen->player, message);
            } else {
                libc_sprintf(text, text_get(0x3414), screen->name);
                mp_menu_show_message_box(view, mp_player_details_empty_label, text, 4, 0, 0, 0, 0.6f);
            }
            return 1;
        case 19:
            list = 0;
            if (friends->ready && friends->selected >= 0) {
                list = &friends->lists[friends->selected];
            }
            if (list->count < 0x40) {
                screen->items[19]->methods->setState(screen->items[19], 3, 0);
                screen->items[21]->methods->setState(screen->items[21], 3, 0);
                mp_buddies_add(friends, screen->player);
                mp_menu_play_sound(0x96);
                return 1;
            }
            libc_sprintf(message, mp_player_details_blank_message);
            menu = mp_menu_manager;
            mp_menu_show_message_box(menu, text_get(0x184D), message, 4, 0, 0, 0, 0.6f);
            mp_menu_play_sound(0x97);
            return 0;
        case 17:
            return 1;
        case 20:
            screen->items[20]->methods->setState(screen->items[20], 3, 0);
            mp_buddies_remove(friends, screen->player);
            mp_menu_play_sound(0x9A);
            return 1;
        case 21:
            list = 0;
            if (ignored->ready && ignored->selected >= 0) {
                list = &ignored->lists[ignored->selected];
            }
            if (list->count < 0x1A) {
                mp_menu_play_sound(0x98);
                screen->items[21]->methods->setState(screen->items[21], 3, 0);
                screen->items[19]->methods->setState(screen->items[19], 3, 0);
                mp_ignore_add(ignored, screen->player);
            } else {
                mp_menu_play_sound(0x99);
                menu = mp_menu_manager;
                mp_menu_show_message_box(menu, text_get(0x18D3), mp_player_details_empty_label, 4, 0, 0, 0, 0.6f);
            }
            return 1;
        case 22:
            screen->items[22]->methods->setState(screen->items[22], 3, 0);
            mp_ignore_remove(ignored, screen->player);
            mp_menu_play_sound(0x9B);
            return 1;
        case 23:
            if (clan->id < 0 || !clan->leads) {
                return 1;
            }
            screen->items[23]->methods->setState(screen->items[23], 0, 0);
            screen->items[24]->methods->setState(screen->items[24], 3, 0);
            mp_clan_invite(clan, screen->player, clan->name);
            screen->clanPending = 1;
            screen->refreshClan = 1;
            return 1;
        case 24:
            if (clan->id < 0 || !clan->leads) {
                return 1;
            }
            screen->items[23]->methods->setState(screen->items[23], 3, 0);
            screen->items[24]->methods->setState(screen->items[24], 0, 0);
            mp_clan_revoke_invite(clan, screen->player);
            screen->clanPending = 1;
            screen->refreshClan = 1;
            return 1;
        case 25:
            if (clan->id < 0 || !clan->leads) {
                return 1;
            }
            libc_sprintf(message, text_get(0x1038), screen->name);
            menu = mp_menu_manager;
            answer = mp_menu_show_message_box(menu, message, text_get(0x1031), 3, 0, 0, 0, 0.6f);
            if (answer == 1) {
                screen->items[25]->methods->setState(screen->items[25], 0, 0);
                screen->items[23]->methods->setState(screen->items[23], 3, 0);
                mp_clan_remove_member(clan, screen->player);
                mp_clan_send_disband_message_from_details(screen->player);
                screen->clanPending = answer;
                screen->refreshClan = answer;
            }
            return 1;
        }
    }
    if (screen->focus != -1) {
        mp_screen_set_hint(screen, screen->items[screen->focus]->methods->hint(screen->items[screen->focus]));
    } else {
        mp_screen_set_hint(screen, 0xFFFFFFFF);
    }
    return 0;
}
