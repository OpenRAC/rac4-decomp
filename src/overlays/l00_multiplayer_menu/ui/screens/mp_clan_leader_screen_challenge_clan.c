#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Clan {
    s32 id;
    char tag[0x3C];
} Clan;

typedef struct Account {
    u8 pad0[0x40];
    s32 online;
    u8 pad44[4];
    u8 pad48[0x24];
    s32 clan;
} Account;

typedef struct Membership {
    u8 pad0[0x24];
    s32 clan;
} Membership;

typedef struct Record {
    u8 pad0[0x20];
    char name[0x20];
    s32 leader;
} Record;

typedef struct Player {
    u8 pad0[0x1C];
    s32 id;
    s32 leader;
} Player;

typedef struct PlayerList {
    s32 f0;
    s32 count;
    Player **players;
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

typedef struct Session {
    u8 pad0[0x38];
    Friends *friends;
    Clan *clan;
    u8 pad40[0xC];
    Ignored *ignored;
    u8 pad50[0xC];
    void *accounts;
} Session;

typedef struct Recent {
    s32 id;
    u8 pad4[0x14];
} Recent;

extern void *mp_menu_manager;
extern Session *mp_session;
extern Recent mp_listed_players[];
extern char mp_clan_leader_empty_label[];
extern char mp_clan_challenge_choice_texts[][0x40];
extern char *mp_clan_challenge_choice_rows[];

extern char *text_get(s32);
extern Account *mp_player_lookup_account_info(void *, s32);
extern Record *mp_clan_find_by_id(Clan *, s32, s32);
extern char *libc_strcpy(char *, char *);
extern s32 libc_strlen(char *);
extern s32 libc_sprintf(char *, char *, ...);
extern void text_from_utf8_n_mp(char *, char *, s32);
extern s32 mp_menu_show_choice_box(void *, char *, char **, s32, s32, s32, s32);
extern void mp_menu_play_sound(s32);
extern s32 mp_menu_show_text_entry(void *, char *, char *, s32, s32, s32, s32, s32, s32);
extern Player *mp_clan_find_by_name(Clan *, char *);
extern s32 mp_menu_show_message_box(void *, char *, char *, s32, s32, s32, s32, f32);
extern s32 mp_clan_challenge_send(s32, s32);

/* Whether a player is known and online. */
static __inline__ u8 is_online(void *accounts, s32 id) {
    Account *account = mp_player_lookup_account_info(accounts, id);
    u8 online;

    return online = account != 0 && account->online != 0;
}

/* Whether a player stands in the selected list of ignored players. */
static __inline__ u8 is_ignored(Ignored *ignored, s32 id) {
    s32 found = 0;
    PlayerList *list = 0;
    s32 i;

    if (ignored->ready != 0 && ignored->selected >= 0) {
        list = &ignored->lists[ignored->selected];
    }
    if (list != 0) {
        for (i = 0; i < list->count; i++) {
            if (list->players[i]->id == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Whether an answer is the first button. */
static __inline__ s32 is_yes(s32 answer) {
    if (answer == 0x10) {
        return 1;
    }
    return 0;
}

/* Challenges another clan: offers the clans of friends and recent players whose leader is online, or asks for a clan's name, and sends the challenge to its leader. */
void mp_clan_leader_screen_challenge_clan(void) {
    s32 clans[20];
    s32 leaders[20];
    char names[20][0x10];
    char *rows[0x10];
    char typed[0x10];
    char text[0x80];
    void *view = mp_menu_manager;
    Clan *clan = mp_session->clan;
    Ignored *ignored = mp_session->ignored;
    void *accounts = mp_session->accounts;
    PlayerList *list = 0;
    s32 count = 1;
    s32 i;
    s32 k;
    s32 choice;
    s32 target;
    s32 leader;
    s32 done;
    Player *found;

    rows[0] = text_get(0x1704);
    clans[0] = -1;
    if (mp_session->friends->ready != 0 && mp_session->friends->selected >= 0) {
        list = &mp_session->friends->lists[mp_session->friends->selected];
    }
    if (list != 0) {
        s32 n;

        for (n = 0; n < list->count && count < 20; n++) {
            Player *item = list->players[n];
            Account *account;
            Membership *member;
            Record *record;

            if (item != 0 && item->id >= 0) {
                account = mp_player_lookup_account_info(accounts, item->id);
                if (account != 0 && account->online != 0) {
                    member = (Membership *)account->pad48;
                    if (member->clan != clan->id && member->clan >= 0) {
                        s32 k;
                        s32 listed = 0;

                        for (k = 0; k < count; k++) {
                            listed |= clans[k] == member->clan;
                        }
                        if (!listed) {
                            record = mp_clan_find_by_id(clan, item->id, member->clan);
                            if (record != 0) {
                                if (record->leader == item->id || is_online(accounts, record->leader)) {
                                    rows[count] = names[count];
                                    clans[count] = member->clan;
                                    leaders[count] = record->leader;
                                    libc_strcpy(rows[count], record->name);
                                    count++;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 11 && count < 20; i++) {
        if (mp_listed_players[i].id >= 0) {
            Account *account;
            Membership *member;
            Record *record;

            account = mp_player_lookup_account_info(accounts, mp_listed_players[i].id);
            if (account != 0 && account->online != 0) {
                member = (Membership *)account->pad48;
                if (member->clan != clan->id && member->clan >= 0) {
                    s32 k;
                    s32 listed = 0;

                    for (k = 0; k < count; k++) {
                        listed |= clans[k] == member->clan;
                    }
                    if (!listed) {
                        record = mp_clan_find_by_id(clan, mp_listed_players[i].id, member->clan);
                        if (record != 0) {
                            if (record->leader == mp_listed_players[i].id || is_online(accounts, record->leader)) {
                                rows[count] = names[count];
                                clans[count] = member->clan;
                                leaders[count] = record->leader;
                                libc_strcpy(rows[count], record->name);
                                count++;
                            }
                        }
                    }
                }
            }
        }
    }
    target = -1;
    leader = -1;
    if (count >= 2) {
        for (k = 0; k < count; k++) {
            text_from_utf8_n_mp(mp_clan_challenge_choice_texts[k], *(rows + k), libc_strlen(*(rows + k)));
            mp_clan_challenge_choice_rows[k] = mp_clan_challenge_choice_texts[k];
        }
        choice = mp_menu_show_choice_box(view, text_get(0x1705), mp_clan_challenge_choice_rows, count, 0, 0, 1);
        if (choice < 0) {
            return;
        }
        target = clans[choice];
        leader = leaders[choice];
        libc_strcpy(typed, rows[choice]);
    }
    if (target < 0) {
        typed[0] = 0;
        mp_menu_play_sound(0xA2);
        if (mp_menu_show_text_entry(view, mp_clan_leader_empty_label, typed, 0, 0x10, 0, 0, 0, 0) == 2 || libc_strlen(typed) == 0) {
            mp_menu_play_sound(0xA3);
            return;
        }
        mp_menu_play_sound(0xA4);
        found = mp_clan_find_by_name(mp_session->clan, typed);
        if (found == 0) {
            libc_sprintf(text, text_get(0x1694), typed);
            mp_menu_show_message_box(view, mp_clan_leader_empty_label, text, 4, 0, 0, 0, 0.6f);
            return;
        }
        target = found->id;
        leader = found->leader;
    }
    if (target == clan->id) {
        mp_menu_show_message_box(view, mp_clan_leader_empty_label, text_get(0x1693), 4, 0, 0, 0, 0.6f);
        return;
    }
    if (!is_online(mp_session->accounts, leader)) {
        libc_sprintf(text, text_get(0x1695), typed);
        mp_menu_show_message_box(view, mp_clan_leader_empty_label, text, 4, 0, 0, 0, 0.6f);
        return;
    }
    if (is_ignored(ignored, leader)) {
        libc_sprintf(text, text_get(0x363A), typed);
        mp_menu_show_message_box(view, mp_clan_leader_empty_label, text, 4, 0, 0, 0, 0.6f);
        return;
    }
    do {
        if (mp_clan_challenge_send(target, leader) != 0) {
            return;
        }
        done = is_yes(mp_menu_show_message_box(view, text_get(0x2ED6), text_get(0x341D), 0x18, 0, 0, 0, 0.6f));
    } while (!done);
}
