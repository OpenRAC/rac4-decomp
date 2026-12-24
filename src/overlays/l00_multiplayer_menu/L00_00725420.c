#include "common.h"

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

typedef struct List {
    s32 f0;
    s32 count;
    Player **players;
} List;

typedef struct Friends {
    u8 ready;
    u8 pad1[3];
    s32 selected;
    u8 pad8[0x20];
    List lists[1];
} Friends;

typedef struct Ignored {
    u8 ready;
    u8 pad1[3];
    s32 selected;
    u8 pad8[0x28];
    List lists[1];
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

extern void *D_00220D14;
extern Session *D_002233A4;
extern Recent D_001E0C70[];
extern char D_00220E90[];
extern char D_003C4860[][0x40];
extern char *D_003C4D60[];

extern char *func_0045E038(s32);
extern Account *func_L00_007766E8(void *, s32);
extern Record *func_L00_0076C1F0(Clan *, s32, s32);
extern char *func_0011A9EC(char *, char *);
extern s32 func_0011AB04(char *);
extern s32 func_0011D920(char *, char *, ...);
extern void func_L00_005C17B0(char *, char *, s32);
extern s32 func_L00_00719C68(void *, char *, char **, s32, s32, s32, s32);
extern void func_L00_007647B0(s32);
extern s32 func_L00_00719B80(void *, char *, char *, s32, s32, s32, s32, s32, s32);
extern Player *func_L00_0076BFA0(Clan *, char *);
extern s32 func_L00_00719A28(void *, char *, char *, s32, s32, s32, s32, f32);
extern s32 func_L00_0070A668(s32, s32);

/* Whether a player is known and online. */
static __inline__ u8 is_online(void *accounts, s32 id) {
    Account *account = func_L00_007766E8(accounts, id);
    u8 online;

    return online = account != 0 && account->online != 0;
}

/* Whether a player stands in the selected list of ignored players. */
static __inline__ u8 is_ignored(Ignored *ignored, s32 id) {
    s32 found = 0;
    List *list = 0;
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
void func_L00_00725420(void) {
    s32 clans[20];
    s32 leaders[20];
    char names[20][0x10];
    char *rows[0x10];
    char typed[0x10];
    char text[0x80];
    void *view = D_00220D14;
    Clan *clan = D_002233A4->clan;
    Ignored *ignored = D_002233A4->ignored;
    void *accounts = D_002233A4->accounts;
    List *list = 0;
    s32 count = 1;
    s32 i;
    s32 k;
    s32 choice;
    s32 target;
    s32 leader;
    s32 done;
    Player *found;

    rows[0] = func_0045E038(0x1704);
    clans[0] = -1;
    if (D_002233A4->friends->ready != 0 && D_002233A4->friends->selected >= 0) {
        list = &D_002233A4->friends->lists[D_002233A4->friends->selected];
    }
    if (list != 0) {
        s32 n;

        for (n = 0; n < list->count && count < 20; n++) {
            Player *item = list->players[n];
            Account *account;
            Membership *member;
            Record *record;

            if (item != 0 && item->id >= 0) {
                account = func_L00_007766E8(accounts, item->id);
                if (account != 0 && account->online != 0) {
                    member = (Membership *)account->pad48;
                    if (member->clan != clan->id && member->clan >= 0) {
                        s32 k;
                        s32 listed = 0;

                        for (k = 0; k < count; k++) {
                            listed |= clans[k] == member->clan;
                        }
                        if (!listed) {
                            record = func_L00_0076C1F0(clan, item->id, member->clan);
                            if (record != 0) {
                                if (record->leader == item->id || is_online(accounts, record->leader)) {
                                    rows[count] = names[count];
                                    clans[count] = member->clan;
                                    leaders[count] = record->leader;
                                    func_0011A9EC(rows[count], record->name);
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
        if (D_001E0C70[i].id >= 0) {
            Account *account;
            Membership *member;
            Record *record;

            account = func_L00_007766E8(accounts, D_001E0C70[i].id);
            if (account != 0 && account->online != 0) {
                member = (Membership *)account->pad48;
                if (member->clan != clan->id && member->clan >= 0) {
                    s32 k;
                    s32 listed = 0;

                    for (k = 0; k < count; k++) {
                        listed |= clans[k] == member->clan;
                    }
                    if (!listed) {
                        record = func_L00_0076C1F0(clan, D_001E0C70[i].id, member->clan);
                        if (record != 0) {
                            if (record->leader == D_001E0C70[i].id || is_online(accounts, record->leader)) {
                                rows[count] = names[count];
                                clans[count] = member->clan;
                                leaders[count] = record->leader;
                                func_0011A9EC(rows[count], record->name);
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
            func_L00_005C17B0(D_003C4860[k], *(rows + k), func_0011AB04(*(rows + k)));
            D_003C4D60[k] = D_003C4860[k];
        }
        choice = func_L00_00719C68(view, func_0045E038(0x1705), D_003C4D60, count, 0, 0, 1);
        if (choice < 0) {
            return;
        }
        target = clans[choice];
        leader = leaders[choice];
        func_0011A9EC(typed, rows[choice]);
    }
    if (target < 0) {
        typed[0] = 0;
        func_L00_007647B0(0xA2);
        if (func_L00_00719B80(view, D_00220E90, typed, 0, 0x10, 0, 0, 0, 0) == 2 || func_0011AB04(typed) == 0) {
            func_L00_007647B0(0xA3);
            return;
        }
        func_L00_007647B0(0xA4);
        found = func_L00_0076BFA0(D_002233A4->clan, typed);
        if (found == 0) {
            func_0011D920(text, func_0045E038(0x1694), typed);
            func_L00_00719A28(view, D_00220E90, text, 4, 0, 0, 0, 0.6f);
            return;
        }
        target = found->id;
        leader = found->leader;
    }
    if (target == clan->id) {
        func_L00_00719A28(view, D_00220E90, func_0045E038(0x1693), 4, 0, 0, 0, 0.6f);
        return;
    }
    if (!is_online(D_002233A4->accounts, leader)) {
        func_0011D920(text, func_0045E038(0x1695), typed);
        func_L00_00719A28(view, D_00220E90, text, 4, 0, 0, 0, 0.6f);
        return;
    }
    if (is_ignored(ignored, leader)) {
        func_0011D920(text, func_0045E038(0x363A), typed);
        func_L00_00719A28(view, D_00220E90, text, 4, 0, 0, 0, 0.6f);
        return;
    }
    do {
        if (func_L00_0070A668(target, leader) != 0) {
            return;
        }
        done = is_yes(func_L00_00719A28(view, func_0045E038(0x2ED6), func_0045E038(0x341D), 0x18, 0, 0, 0, 0.6f));
    } while (!done);
}
