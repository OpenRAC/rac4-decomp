#include "common.h"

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

typedef struct List {
    s32 f0;
    s32 count;
    void *players;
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

extern void *D_00220D14;
extern Session *D_002233A4;
s32 D_0022137C = 0;
extern char D_00221368[];
extern char D_00221380[];

extern char *func_0045E038(s32);
extern void *func_0011A518(void *, s32, s32);
extern s32 func_0011AB04(char *);
extern s32 func_0011D920(char *, char *, ...);
extern void func_L00_0070B310(s32);
extern s32 func_L00_00719A28(void *, char *, char *, s32, s32, s32, s32, f32);
extern s32 func_L00_00719B80(void *, char *, char *, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_0071B550(Screen *, s32);
extern void func_L00_0071BA48(Screen *, u32);
extern void func_L00_00750A90(Screen *);
extern void func_L00_00751208(Screen *);
extern void func_L00_007513B8(Screen *);
extern void func_L00_007515C0(Screen *);
extern void func_L00_00751828(s32, char *);
extern void func_L00_007647B0(s32);
extern s32 func_L00_00766A78(Friends *, s32);
extern s32 func_L00_00766C20(Friends *, s32);
extern s32 func_L00_00767A50(Clan *, s32);
extern s32 func_L00_00768F10(Clan *, s32, char *);
extern s64 func_L00_007690F8(Clan *, s32);
extern s32 func_L00_007692B0(Clan *, s32);
extern s32 func_L00_00771528(Ignored *, s32);
extern s32 func_L00_007716D8(Ignored *, s32);
extern Account *func_L00_007766E8(void *, s32);

/* Whether a player is known and online. */
static __inline__ u8 is_online(void *accounts, s32 id) {
    Account *account = func_L00_007766E8(accounts, id);
    u8 online;

    return online = account != 0 && account->online != 0;
}

/* Handles a button on the page of another player: a message, friends, ignored players and the clan. Returns 1 when the event is used up. */
s32 func_L00_007502E0(Screen *screen, s32 event) {
    char message[0x180];
    char text[0x100];
    void *view = D_00220D14;
    Friends *friends = D_002233A4->friends;
    Clan *clan = D_002233A4->clan;
    Ignored *ignored = D_002233A4->ignored;
    void *accounts = D_002233A4->accounts;
    List *list;
    void *menu;
    s32 answer;

    if (func_L00_0071B550(screen, event)) {
        return 1;
    }
    if ((D_0022137C++ & 0x3F) == 0) {
        func_L00_00751208(screen);
        func_L00_007513B8(screen);
        func_L00_007515C0(screen);
        func_L00_00750A90(screen);
    }
    if ((D_0022137C & 0x1FF) == 0) {
        screen->refreshAccount = 1;
        screen->refreshClan = 1;
    }
    if (event == 6) {
        func_L00_007647B0(0x9C);
        func_L00_00767A50(D_002233A4->clan, 0);
        screen->refreshClan = 1;
        screen->refreshAccount = 1;
        screen->refreshStats = 1;
    } else if (event == 7) {
        switch (screen->focus) {
        case 18:
            func_0011A518(message, 0, sizeof(message));
            menu = D_00220D14;
            if (func_L00_00719B80(menu, func_0045E038(0xFE1), message, 0, 0x2F, 0, 0, 0, 1) == 2 || func_0011AB04(message) == 0) {
                return 1;
            }
            if (is_online(accounts, screen->player)) {
                func_L00_00751828(screen->player, message);
            } else {
                func_0011D920(text, func_0045E038(0x3414), screen->name);
                func_L00_00719A28(view, D_00221368, text, 4, 0, 0, 0, 0.6f);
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
                func_L00_00766A78(friends, screen->player);
                func_L00_007647B0(0x96);
                return 1;
            }
            func_0011D920(message, D_00221380);
            menu = D_00220D14;
            func_L00_00719A28(menu, func_0045E038(0x184D), message, 4, 0, 0, 0, 0.6f);
            func_L00_007647B0(0x97);
            return 0;
        case 17:
            return 1;
        case 20:
            screen->items[20]->methods->setState(screen->items[20], 3, 0);
            func_L00_00766C20(friends, screen->player);
            func_L00_007647B0(0x9A);
            return 1;
        case 21:
            list = 0;
            if (ignored->ready && ignored->selected >= 0) {
                list = &ignored->lists[ignored->selected];
            }
            if (list->count < 0x1A) {
                func_L00_007647B0(0x98);
                screen->items[21]->methods->setState(screen->items[21], 3, 0);
                screen->items[19]->methods->setState(screen->items[19], 3, 0);
                func_L00_00771528(ignored, screen->player);
            } else {
                func_L00_007647B0(0x99);
                menu = D_00220D14;
                func_L00_00719A28(menu, func_0045E038(0x18D3), D_00221368, 4, 0, 0, 0, 0.6f);
            }
            return 1;
        case 22:
            screen->items[22]->methods->setState(screen->items[22], 3, 0);
            func_L00_007716D8(ignored, screen->player);
            func_L00_007647B0(0x9B);
            return 1;
        case 23:
            if (clan->id < 0 || !clan->leads) {
                return 1;
            }
            screen->items[23]->methods->setState(screen->items[23], 0, 0);
            screen->items[24]->methods->setState(screen->items[24], 3, 0);
            func_L00_00768F10(clan, screen->player, clan->name);
            screen->clanPending = 1;
            screen->refreshClan = 1;
            return 1;
        case 24:
            if (clan->id < 0 || !clan->leads) {
                return 1;
            }
            screen->items[23]->methods->setState(screen->items[23], 3, 0);
            screen->items[24]->methods->setState(screen->items[24], 0, 0);
            func_L00_007690F8(clan, screen->player);
            screen->clanPending = 1;
            screen->refreshClan = 1;
            return 1;
        case 25:
            if (clan->id < 0 || !clan->leads) {
                return 1;
            }
            func_0011D920(message, func_0045E038(0x1038), screen->name);
            menu = D_00220D14;
            answer = func_L00_00719A28(menu, message, func_0045E038(0x1031), 3, 0, 0, 0, 0.6f);
            if (answer == 1) {
                screen->items[25]->methods->setState(screen->items[25], 0, 0);
                screen->items[23]->methods->setState(screen->items[23], 3, 0);
                func_L00_007692B0(clan, screen->player);
                func_L00_0070B310(screen->player);
                screen->clanPending = answer;
                screen->refreshClan = answer;
            }
            return 1;
        }
    }
    if (screen->focus != -1) {
        func_L00_0071BA48(screen, screen->items[screen->focus]->methods->hint(screen->items[screen->focus]));
    } else {
        func_L00_0071BA48(screen, 0xFFFFFFFF);
    }
    return 0;
}
