#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Item Item;

typedef struct {
    u8 pad0[0x18];
    s32 (*f18)(Item *, s32);
    void (*f1C)(Item *);
    s32 (*f20)(Item *, s32, s32);
    u8 pad24[0x44 - 0x24];
    u32 (*f44)(Item *);
    u8 pad48[0x88 - 0x48];
    void (*f88)(Item *, s32);
    s32 (*f8C)(Item *);
    s32 (*f90)(Item *);
    s32 (*f94)(Item *);
    u8 pad98[0xA4 - 0x98];
    void (*fA4)(Item *, s32);
    s32 (*fA8)(Item *);
    u8 padAC[0xE8 - 0xAC];
    void (*fE8)(Item *, char *);
} ItemVt;

struct Item {
    u8 pad0[0x58];
    ItemVt *vt;
    u8 pad5C[0x284 - 0x5C];
    char f284[0xCC];
    s32 f350;
    u8 pad354[0x358 - 0x354];
    s32 f358;
    u8 f35C;
};

typedef struct {
    u8 pad0[0x5C];
    char f5C[0x54];
    Item *items[0x60];
    s32 f230;
    u8 f234;
    u8 pad235[0x240 - 0x235];
    s32 f240;
    u8 pad244[0x260 - 0x244];
    u8 f260;
    u8 pad261;
    u8 f262;
    u8 pad263[0x298 - 0x263];
    u8 f298;
    u8 f299;
    u8 pad29A[0x2A4 - 0x29A];
    s32 f2A4;
    Item *f2A8;
    u8 pad2AC[0x2B8 - 0x2AC];
    u8 f2B8;
} Self;

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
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
    Ignored *f4C;
} State;

typedef struct {
    u8 pad0[0x104];
    u8 f104[10];
    u8 f10E[10];
    u8 pad118[0x174 - 0x118];
    s32 f174[10];
    u8 pad19C[0x1A0 - 0x19C];
    s32 f1A0;
    u8 pad1A4[0x1A6 - 0x1A4];
    u8 f1A6;
} Lobby;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x34 - 0x14];
    s32 f34;
    u8 pad38[0x124 - 0x38];
    s32 f124;
    u8 pad128[0x218 - 0x128];
    s32 f218;
    u8 pad21C[0x250 - 0x21C];
    u8 f250;
    u8 f251;
    u8 pad252[0x2DC - 0x252];
    s32 f2DC;
    u8 pad2E0[0x490 - 0x2E0];
    u8 f490[0x100];
} Session;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8;
} Popup;

typedef struct {
    u8 pad0[0x108];
    Popup *f108;
} Ui;

typedef struct {
    u8 pad0[0x470];
} Request;

extern Session online_session_state;
extern Lobby *match_setup;
extern Ui *mp_menu_manager;
extern char D_00221620[];
extern State *mp_session;
extern s32 D_003B1720[];

extern s32 libc_memset(void *, s32, s32);
extern char *libc_strcpy(char *, const char *);
extern s32 libc_strlen(const char *);
extern s32 func_0015CB28(s32);
extern void func_0015F0D0(void);
extern s32 func_0015F368(s32);
extern s32 func_0015F430(s32);
extern void func_00161148(s32);
extern void func_00162840(u32, u32);
extern char *text_get(s32);
extern s32 gui_element_get_position_level(s32, f32 *, f32 *);
extern s32 func_L00_007083C8(void);
extern s32 func_L00_0070A2E0(char *, s32, s32);
extern s32 func_L00_0070C368(Request *);
extern void func_L00_0070C3E0(Request *, s32);
extern s32 func_L00_0070C410(s32);
extern void func_L00_0070C528(Request *, s32, s32);
extern void mp_game_setting_write(Request *, s32, u8 *);
extern s32 mp_menu_show_message_box(void *, const char *, const char *, s32, s32 (*)(void), s32, f32, s32);
extern s32 func_L00_00719AF0(void *, const char *, s32, s32 (*)(void), f32, f32);
extern void func_L00_00719D28(void *, s32, s32 (*)(void));
extern s32 func_L00_00719EE8(void);
extern s32 func_L00_0071B550(Self *, s32);
extern void func_L00_0071BA48(Self *, u32);
extern void mp_screen_trim_widget_text(Self *, s32, s32);
extern void func_L00_007410B8(Item *);
extern s16 func_L00_00741918(Item *);
extern char *func_L00_00741920(Item *);
extern void func_L00_00741990(Item *);
extern void func_L00_00741A40(Item *);
extern void func_L00_00741A70(Item *);
extern s32 func_L00_00757660(Self *);
extern s32 func_L00_00759E48(Self *);
extern s32 func_L00_0075A6D0(Self *);
extern void func_L00_0075A810(Self *);
extern void func_L00_0075A8F8(Self *);
extern void func_L00_0075B060(Self *);
extern s32 func_L00_0075B498(Self *);
extern void mp_lobby_update_average_rank(Self *);
extern void func_L00_0075BA00(Self *, s32);
extern void func_L00_0075BD20(Self *);
extern void func_L00_0075C2C8(Self *);
extern void func_L00_0075CA98(Self *);
extern s32 func_L00_0075CCE8(Self *, s32);
extern void func_L00_007647B0(s32);
extern void func_L00_00764958(s32, s32, s32, s32, s32, s32, s32, s32);

/* The message box that is open, if any. */
static __inline__ Popup *open_popup(Ui *ui) {
    Popup *popup = ui->f108;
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
            if (g->list[i]->f1C == id) {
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

    func_L00_0070C368(&request);
    func_L00_0070C528(&request, func_L00_0070C410(0x44), 1);
    mp_game_setting_write(&request, 0x44, online_session_state.f490);
    match_setup->f10E[0] = 7;
    match_setup->f1A0 = online_session_state.f218 + 4000;
    func_00161148(2);
    func_0015F0D0();
    func_L00_0070C3E0(&request, 2);
}

/* Shows the list of players again in place of the message line. */
static __inline__ void show_list(Self *self) {
    func_L00_007647B0(0x94);
    self->f2B8 = 0;
    self->items[51]->vt->f20(self->items[51], 2, 0);
    self->items[50]->vt->f20(self->items[50], 4, 0);
}

/*
 * Input of the lobby: the message line, the list of players, the start of the game and invitations. The one do while (0)
 * stands where plain wording loads two arguments of a call in the other order.
 */
s32 func_L00_00759220(Self *self, s32 button) {
    Ignored *ignored = mp_session->f4C;
    Ui *ui = mp_menu_manager;
    s32 result;
    s32 i;

    if (self->f262 == 0) {
        func_L00_0075BD20(self);
    } else {
        func_L00_0075B060(self);
        func_L00_0075A8F8(self);
        mp_lobby_update_average_rank(self);
    }
    if (open_popup(ui) != 0) {
        return 0;
    }
    if (self->f299 != 0) {
        char *title = text_get(0x33E9);

        mp_menu_show_message_box(ui, title, text_get(0x3634), 4, func_L00_00719EE8, 0, 0.6f, 0);
        self->f299 = 0;
    }
    {
        s32 first = self->items[9]->vt->f90(self->items[9]);
        s32 visible = self->items[9]->vt->f8C(self->items[9]);
        s32 total = self->items[9]->vt->f94(self->items[9]);

        func_L00_00764958(first, visible, total, self->f240 | 0x17, self->f240 | 0x18, self->f240 | 0x16, self->f240 | 0x15, self->f240 | 0x13);
    }
    func_L00_0075A810(self);
    func_L00_0075CA98(self);
    for (i = 0; i < 10; i++) {
        if (match_setup->f104[i] != 0xFF) {
            if (func_0015CB28(match_setup->f174[i])) {
                func_00162840(match_setup->f104[i], 1);
            } else {
                func_00162840(match_setup->f104[i], 0);
            }
        }
    }
    if (online_session_state.f251 != 0 || online_session_state.f2DC != 0) {
        mp_menu_show_message_box(ui, D_00221620, text_get(0x131F), 4, 0, 0, 0.6f, 0);
        func_L00_0075BA00(self, 0);
        return 1;
    }
    if (match_setup != 0) {
        s32 at;

        for (at = 0; at < 10; at++) {
            if (match_setup->f104[at] == online_session_state.f10 && match_setup->f10E[at] == 5) {
                func_L00_0075BA00(self, 1);
                return 1;
            }
        }
        if (match_setup->f10E[0] < 7) {
            if (self->f2B8 == 0 && func_L00_0075B498(self)) {
                return 1;
            }
        } else if (online_session_state.f251 == 0) {
            if (match_setup->f1A0 != -1 && (online_session_state.f218 + 6000 < match_setup->f1A0 || online_session_state.f218 >= match_setup->f1A0)) {
                func_L00_0075C2C8(self);
                return 1;
            }
        }
        if (online_session_state.f251 == 0 && online_session_state.f250 != 0 && self->f260 != 0 && self->f2B8 == 0 && button == 6 &&
            self->f2A4 + 2000 < online_session_state.f218 && match_setup->f10E[0] < 7 && func_L00_00757660(self)) {
            start_countdown();
            return 1;
        }
    }
    if (D_003B1720[0] != 0 && self->f2B8 == 0) {
        if (func_L00_007083C8()) {
            func_L00_00741A40(self->f2A8);
        } else {
            func_L00_00741A70(self->f2A8);
        }
        func_L00_007647B0(0x93);
        self->f2B8 = 1;
        self->items[51]->vt->f20(self->items[51], 4, 0);
        self->items[50]->vt->f20(self->items[50], 2, 0);
        self->f230 = 51;
    }
    if ((u32)(self->f230 - 10) < 9 && button == 2) {
        if (self->f230 - 9 != match_setup->f1A6) {
            func_L00_007647B0(3);
            self->f234 = 1;
        }
    } else if ((u32)(self->f230 - 11) < 9 && button == 1) {
        func_L00_007647B0(3);
        self->f234 = 1;
    } else if (self->f230 == 10 && button == 1) {
        func_L00_007647B0(0x92);
        self->f234 = 1;
    } else if (self->f230 == 19 && button == 2) {
        func_L00_007647B0(0x92);
        self->f234 = 1;
    }
    if (self->f230 == 51 && self->f2B8 != 0 && open_popup(ui) == 0) {
        Item *line;
        s32 used;
        u32 id;

        if (button == 5) {
            show_list(self);
            self->f230 = 50;
            func_L00_0071BA48(self, self->items[50]->vt->f44(self->items[50]));
            func_L00_00741990(self->f2A8);
            self->items[50]->vt->fE8(self->items[50], D_00221620);
            return 1;
        }
        used = self->f2A8->vt->f18(self->f2A8, button);
        if (used == 0 && func_L00_00741918(self->f2A8)) {
            self->items[50]->vt->fE8(self->items[50], D_00221620);
            if (libc_strlen(func_L00_00741920(self->f2A8))) {
                func_L00_0070A2E0(func_L00_00741920(self->f2A8), 0, -1);
            }
            do {
                show_list(self);
                self->f230 = 50;
                id = self->items[50]->vt->f44(self->items[50]);
            } while (0);
            func_L00_0071BA48(self, id);
            func_L00_00741990(self->f2A8);
            return 1;
        }
        line = self->f2A8;
        if (line->f35C == 0 && (used == 0 || button == 1 || button == 2 || button == 3 || button == 4)) {
            return 1;
        }
        libc_strcpy(self->f5C, line->f284);
        self->items[50]->vt->fE8(self->items[50], self->f5C);
        mp_screen_trim_widget_text(self, 50, self->f240 | 4);
        return 1;
    }
    if (self->f2B8 == 0) {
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
            if (match_setup != 0 && match_setup->f10E[0] < 7) {
                func_L00_007647B0(0x90);
                func_L00_00719D28(mp_menu_manager, online_session_state.f124, func_L00_00719EE8);
                func_L00_007647B0(0x91);
                return 1;
            }
        }
    }
    if (button == 5) {
        func_L00_0075A6D0(self);
        return 1;
    }
    if (button == 8 && match_setup->f10E[0] < 7) {
        char name[0x10];
        f32 x, y;
        s32 id;

        libc_memset(name, 0, 0x10);
        gui_element_get_position_level(self->f240 | 0x22, &x, &y);
        id = func_L00_00719AF0(ui, text_get(0xFD0), self->f298, func_L00_00719EE8, x, y);
        if (self->f2A8->f358 & 1) {
            func_L00_007410B8(self->f2A8);
        }
        self->f2A8->vt->f1C(self->f2A8);
        self->f2A8->f350 = 0x3F;
        if (id != -1) {
            func_L00_007647B0(0x95);
            if (id == online_session_state.f34) {
                mp_menu_show_message_box(ui, D_00221620, text_get(0x3635), 4, 0, 0, 0.6f, 0);
            } else if (is_ignored(ignored, id)) {
                mp_menu_show_message_box(ui, D_00221620, text_get(0x3631), 4, 0, 0, 0.6f, 0);
            } else if (online_session_state.f250 == 0 && func_0015F368(id)) {
                mp_menu_show_message_box(ui, D_00221620, text_get(0x3636), 4, 0, 0, 0.6f, 0);
            } else if (online_session_state.f250 != 0 && func_0015F368(id)) {
                char *title = text_get(0x1031);

                if (mp_menu_show_message_box(ui, title, text_get(0x3637), 3, func_L00_00719EE8, 0, 0.6f, 0) == 1) {
                    func_0015F430(id);
                    func_L00_0075CCE8(self, id);
                }
            } else {
                func_L00_0075CCE8(self, id);
            }
        }
        return 1;
    }
    result = 0;
    if (match_setup == 0 || match_setup->f10E[0] < 7) {
        if (button == 7) {
            result = func_L00_00759E48(self);
        }
        if (result == 0) {
            result = func_L00_0071B550(self, button);
        }
        if (result != 0) {
            return 1;
        }
    }
    return result;
}
