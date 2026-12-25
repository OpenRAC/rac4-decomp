#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Widget Widget;

typedef struct {
    u8 pad0[0x24];
    void (*f24)(Widget *, s32, s32);
    u8 pad28[0x44 - 0x28];
    s32 (*f44)(Widget *);
    u8 pad48[0x8C - 0x48];
    s32 (*f8C)(Widget *);
    s32 (*f90)(Widget *);
    s32 (*f94)(Widget *);
    u8 pad98[0xA4 - 0x98];
    void (*fA4)(Widget *, s32);
    s32 (*fA8)(Widget *);
    u8 padAC[0xB4 - 0xAC];
    char *(*fB4)(Widget *);
} Vt;

struct Widget {
    u8 pad0[0x58];
    Vt *vt;
};

typedef struct {
    u8 pad0[0xB0];
    Widget *widgets[4];
    Widget *list;
    u8 padC4[0x104 - 0xC4];
    Widget *f104;
    u8 pad108[0x230 - 0x108];
    s32 selected;
    u8 pad234[0x240 - 0x234];
    s32 mask;
    u8 pad244[0x268 - 0x244];
    s32 ids[64];
} Menu;

typedef struct {
    u8 pad0[0x1C];
    s32 id;
} Player;

typedef struct {
    s32 f0;
    s32 n;
    Player **items;
} Group;

typedef struct {
    u8 valid;
    s32 cur;
    u8 pad8[0x28 - 8];
    Group e[1];
} Friends;

typedef struct {
    u8 valid;
    s32 cur;
    u8 pad8[0x30 - 8];
    Group e[1];
} Ignored;

typedef struct {
    s32 id;
} Who;

typedef struct {
    u8 pad0[0x34];
    Who *self;
    Friends *friends;
    u8 pad3C[0x4C - 0x3C];
    Ignored *ignored;
    u8 pad50[0x5C - 0x50];
    void *players;
} Lobby;

typedef struct {
    u8 pad0[0xD8];
    void *fD8;
    u8 padDC[0x118 - 0xDC];
    s32 f118;
    s32 f11C;
} Manager;

typedef struct {
    u8 pad0[0x18];
    s32 id;
} Account;

extern Lobby *mp_session;
extern Manager *mp_menu_manager;

extern char D_00220DC8[];

extern void libc_sprintf(char *, char *, ...);
extern s32 libc_strlen(char *);
extern char *text_get(s32);
extern void func_L00_0071E6D0(Menu *);
extern void func_L00_0071EA60(Menu *);
extern void func_L00_00764958(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_0071B550(Menu *, s32);
extern void func_L00_0071BA48(Menu *, u32);
extern s32 mp_menu_show_message_box(void *, char *, char *, s32, s32, s32, s32, f32);
extern s32 func_L00_00719B80(void *, char *, char *, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_007647B0(s32);
extern void mp_player_details_set_player(void *, s32, u8);
extern Account *func_L00_00776D08(void *, char *);
extern s32 mp_buddies_add(Friends *, s32);
extern s32 mp_buddies_remove(Friends *, s32);
extern s32 func_L00_007716D8(Ignored *, s32);

/* The current group of the friends list, or 0. */
static __inline__ Group *friends_group(Friends *list) {
    Group *g = 0;
    if (list->valid && list->cur >= 0) {
        g = &list->e[list->cur];
    }
    return g;
}

/* The current group of the ignored list, or 0. */
static __inline__ Group *ignored_group(Ignored *list) {
    Group *g = 0;
    if (list->valid && list->cur >= 0) {
        g = &list->e[list->cur];
    }
    return g;
}

/* Whether the friends list holds the player with this id. */
static __inline__ u8 is_friend(Friends *list, s32 id) {
    s32 found = 0;
    Group *g = friends_group(list);
    s32 i;
    if (g != 0) {
        for (i = 0; i < g->n; i++) {
            if (g->items[i]->id == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Whether the ignored list holds the player with this id. */
static __inline__ u8 is_ignored(Ignored *list, s32 id) {
    s32 found = 0;
    Group *g = ignored_group(list);
    s32 i;
    if (g != 0) {
        for (i = 0; i < g->n; i++) {
            if (g->items[i]->id == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Input of the friends screen: opens a friend's details, adds a friend by name, removes one after a question, or goes on
 * to another screen. Returns 1 when the button was used. */
s32 func_L00_0071DFB0(Menu *menu, s32 event) {
    char name[0x10];
    char message[0x70];
    Lobby *lobby = mp_session;
    Who *self = lobby->self;
    Friends *friends = lobby->friends;
    Ignored *ignored = lobby->ignored;
    void *players = lobby->players;
    Manager *manager = mp_menu_manager;

    func_L00_0071E6D0(menu);
    {
        s32 x = menu->list->vt->f90(menu->list);
        s32 y = menu->list->vt->f8C(menu->list);
        s32 n = menu->list->vt->f94(menu->list);
        s32 mask = menu->mask;
        func_L00_00764958(x, y, n, mask | 0x23, mask | 0x24, mask | 0x22, mask | 0x21, mask | 0x1F);
    }
    if (menu->list->vt->f94(menu->list) > 0) {
        menu->list->vt->f24(menu->list, 4, 0);
        if (menu->selected != -1) {
            func_L00_0071BA48(menu, menu->widgets[menu->selected]->vt->f44(menu->widgets[menu->selected]));
        } else {
            func_L00_0071BA48(menu, -1);
        }
        func_L00_0071EA60(menu);
    } else {
        menu->list->vt->f24(menu->list, 3, 0);
    }
    if (func_L00_0071B550(menu, event) == 1) {
        return 1;
    }
    if (menu->selected == 4) {
        menu->f104->vt->f24(menu->f104, 2, 0);
    } else {
        menu->f104->vt->f24(menu->f104, 1, 0);
    }
    if (event == 7) {
        switch (menu->selected) {
        case 4: {
            s32 row = menu->list->vt->fA8(menu->list);
            if (row != -1) {
                mp_player_details_set_player(manager->fD8, menu->ids[row], 1);
                func_L00_007647B0(0x41);
                manager->f118 = 0x1D;
                return 1;
            }
            break;
        }
        case 5: {
            Account *account;

            if (friends_group(friends)->n >= 64) {
                mp_menu_show_message_box(manager, text_get(0x184D), "", 4, 0, 0, 0, 0.6f);
                return 1;
            }
            name[0] = 0;
            if (func_L00_00719B80(manager, text_get(0xF8E), name, 0, 0xF, 1, 0, 0, 1) == 2) {
                break;
            }
            if (libc_strlen(name) == 0) {
                break;
            }
            account = func_L00_00776D08(players, name);
            if (account != 0 && account->id >= 0) {
                if (account->id != self->id) {
                    if (!is_friend(friends, account->id)) {
                        s32 id = account->id;
                        if (is_ignored(ignored, id)) {
                            func_L00_007716D8(ignored, id);
                        }
                        if (mp_buddies_add(friends, account->id)) {
                            libc_sprintf(message, D_00220DC8, text_get(0xF98));
                        } else {
                            libc_sprintf(message, D_00220DC8, text_get(0xF99));
                        }
                        mp_menu_show_message_box(manager, message, "", 4, 0, 0, 0, 0.6f);
                    } else {
                        mp_menu_show_message_box(manager, "", text_get(0x128F), 4, 0, 0, 0, 0.6f);
                    }
                } else {
                    mp_menu_show_message_box(manager, "", text_get(0x3771), 4, 0, 0, 0, 0.6f);
                }
            } else {
                libc_sprintf(message, text_get(0x1175), name);
                mp_menu_show_message_box(manager, "", message, 4, 0, 0, 0, 0.6f);
            }
            return 1;
        }
        case 6:
            func_L00_007647B0(0x3F);
            manager->f11C = 0x13;
            return 1;
        case 7:
            func_L00_007647B0(0x40);
            manager->f11C = 0x20;
            return 1;
        }
    }
    if (event == 8 && menu->selected == 4) {
        s32 row = menu->list->vt->fA8(menu->list);
        s32 id;
        char *format;

        if (row != -1) {
            id = menu->ids[row];
            if (id >= 0) {
                format = text_get(0x1034);
                libc_sprintf(name, format, menu->list->vt->fB4(menu->list));
                if (mp_menu_show_message_box(manager, text_get(0x1031), name, 3, 0, 0, 0, 0.6f) == 1) {
                    if (mp_buddies_remove(mp_session->friends, id)) {
                        menu->list->vt->fA4(menu->list, 0);
                    }
                }
            }
        }
        return 1;
    }
    if (menu->selected != -1) {
        func_L00_0071BA48(menu, menu->widgets[menu->selected]->vt->f44(menu->widgets[menu->selected]));
    } else {
        func_L00_0071BA48(menu, -1);
    }
    return 0;
}
