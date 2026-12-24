#include "common.h"

typedef struct Item Item;

typedef struct {
    u8 pad0[0x20];
    s32 (*f20)(Item *, s32, s32);
} ItemVt;

struct Item {
    u8 pad0[0x18];
    char f18[0x40];
    ItemVt *vt;
};

typedef struct {
    u8 pad0[0xB0];
    Item *items[0x60];
    s32 f230;
    u8 pad234[0x263 - 0x234];
    u8 f263;
    u8 pad264[0x298 - 0x264];
    u8 f298;
    u8 pad299[0x2B8 - 0x299];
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
    u8 pad8[0x28 - 8];
    Group groups[1];
} Friends;

typedef struct {
    u8 f0;
    s32 f4;
    u8 pad8[0x30 - 8];
    Group groups[1];
} Ignored;

typedef struct {
    u8 pad0[0x38];
    Friends *f38;
    u8 pad3C[0x48 - 0x3C];
    void *f48;
    Ignored *f4C;
} State;

typedef struct {
    char f0[10][16];
    char fA0[10][8];
    u8 fF0[10];
    u8 fFA[10];
    u8 f104[10];
    u8 f10E[10];
    u8 pad118[0x174 - 0x118];
    s32 f174[10];
} Lobby;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x250 - 0x14];
    u8 f250;
    u8 pad251[0x258 - 0x251];
} Session;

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

extern Session D_00172160;
extern Profile D_001DFD70[];
extern Number D_0021DE84;
extern Lobby *D_0021DFE8;
extern void *D_00220D14;
extern char D_00221620[];
extern char D_00221628[];
extern State *D_002233A4;
extern Kinds D_004BFA00;
extern s32 D_004EC530[];

extern void *func_0011A518(void *, s32, s32);
extern char *func_0011AFC8(char *, char *, s32);
extern s32 func_0011D920(char *, const char *, ...);
extern const char *func_0045E038(s32);
extern s32 func_L00_00719A28(void *, const char *, const char *, s32, s32 (*)(void), s32, f32, s32);
extern s32 func_L00_00719C68(void *, const char *, const char **, s32, s32, s32 (*)(void), s32);
extern s32 func_L00_00719D58(void *, s32 *, s32 *, f32, f32, s32, s32, s32, s32, s32, u8, u8, u8, u8, s32 (*)(void));
extern s32 func_L00_00719EE8(void);
extern void func_L00_0075B798(Self *, s32);
extern s32 func_L00_0075C840(Self *, s32, s32 *);
extern s32 func_L00_0075C8C0(Self *, s32);
extern void func_L00_0075C8F8(Self *, s32);
extern s32 func_L00_0075D0E0(Self *);
extern void func_L00_007647B0(s32);
extern s32 func_L00_00766A78(Friends *, s32);
extern s32 func_L00_00766C20(Friends *, s32);
extern s32 func_L00_007700A8(void *, s32, char *, s32, s32, s32, char *);
extern s32 func_L00_00771528(Ignored *, s32);
extern void func_L00_007716D8(Ignored *, s32);

/* The list of friends that is shown, if any. */
static __inline__ Group *friend_group(Friends *p) {
    Group *g = 0;

    if (p->f0 != 0 && p->f4 >= 0) {
        g = &p->groups[p->f4];
    }
    return g;
}

/* The list of ignored players that is shown, if any. */
static __inline__ Group *ignored_group(Ignored *p) {
    Group *g = 0;

    if (p->f0 != 0 && p->f4 >= 0) {
        g = &p->groups[p->f4];
    }
    return g;
}

/* Whether a player is a friend. */
static __inline__ s32 is_friend(Friends *p, s32 id) {
    s32 found = 0;
    s32 i;
    Group *g = friend_group(p);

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

/* Whether a player is ignored. */
static __inline__ s32 is_ignored(Ignored *p, s32 id) {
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

/* Lets the player choose a look; the full choice is there for teams of two or more. */
static __inline__ s32 choose_look(void *ctx, s32 *first, s32 *second, s32 limit, s32 team, u8 a, u8 b, u8 c, u8 e, u8 d) {
    s32 full = 0;

    if (team != 0) {
        full = limit >= 2;
    }
    return func_L00_00719D58(ctx, first, second, 0.0f, 0.0f, 0, limit, full, 1, a, b, e, d, c, func_L00_00719EE8);
}

/* Input on the player list of the lobby: offers what can be done with the chosen player (edit, friend, ignore, remove) and does it. */
s32 func_L00_00759E48(Self *self) {
    s32 ret = 0;
    Friends *friends = D_002233A4->f38;
    Ignored *ignored = D_002233A4->f4C;

    if ((u32)(self->f230 - 10) < 10) {
        Labels labels;
        s32 slot;
        s32 mine;
        s32 at;
        s32 id;
        s32 yes = 1;

        ret = yes;
        {
            Labels made;

            made.s[0] = func_0045E038(0x3437);
            made.s[1] = func_0045E038(0x3438);
            made.s[2] = func_0045E038(0x3427);
            made.s[3] = func_0045E038(0x3428);
            made.s[4] = func_0045E038(0x3439);
            made.s[5] = func_0045E038(0x3429);
            made.s[6] = func_0045E038(0x342A);
            labels = made;
        }
        at = -1;
        slot = func_L00_0075C8C0(self, self->f230 - 10);
        mine = func_L00_0075C840(self, slot, &at);
        if (mine != 0 && at > 0) {
            return 1;
        }
        id = D_0021DFE8->f174[slot];
        if (id != -1 || mine != 0) {
            const char *list[6];
            Kinds kinds;
            char name[0x10];
            char text[0x60];
            s32 has_friend;
            s32 has_ignored;
            s32 n = 0;
            void *ctx;
            s32 r;

            func_0011A518(list, 0, 0x18);
            kinds = D_004BFA00;
            if (mine) {
                has_friend = 0;
            } else {
                has_friend = is_friend(friends, id);
            }
            if (mine) {
                has_ignored = 0;
            } else {
                has_ignored = is_ignored(ignored, id);
            }
            if (D_0021DFE8->f104[slot] == D_00172160.f10) {
                list[n] = labels.s[0];
                kinds.s[n] = 0;
                n++;
            }
            if (D_0021DFE8->f104[slot] != D_00172160.f10) {
                if (has_friend) {
                    list[n] = labels.s[5];
                    kinds.s[n] = 5;
                    n++;
                } else {
                    list[n] = labels.s[2];
                    kinds.s[n] = 2;
                    n++;
                }
                if (has_ignored) {
                    list[n] = labels.s[6];
                    kinds.s[n] = 6;
                    n++;
                } else {
                    list[n] = labels.s[3];
                    kinds.s[n] = 3;
                    n++;
                }
                if (D_00172160.f250 != 0) {
                    list[n] = labels.s[4];
                    kinds.s[n] = 4;
                    n++;
                }
            }
            if (n == 0) {
                return 1;
            }
            ctx = D_00220D14;
            r = func_L00_00719C68(ctx, func_0045E038(0x343A), list, n, 0, func_L00_00719EE8, 1);
            if (r != -1) {
                switch (kinds.s[r]) {
                case 0: {
                    s32 place;
                    s32 first;
                    s32 second;
                    s32 team;
                    s32 limit;
                    s32 flags;

                    if (D_0021DFE8->f10E[slot] >= 6) {
                        func_L00_0075C8F8(self, slot);
                    }
                    team = 0;
                    if (self->f263 != 0) {
                        team = self->f298 == 0;
                    }
                    limit = func_L00_0075D0E0(self);
                    place = -1;
                    func_L00_0075C840(self, slot, &place);
                    flags = (D_001DFD70 + D_0021DE84.value)->f40;
                    second = D_0021DFE8->fF0[slot];
                    first = D_0021DFE8->fFA[slot];
                    if (choose_look(D_00220D14, &first, &second, limit, team, (flags & D_004EC530[0]) != 0,
                                    (flags & D_004EC530[1]) != 0, (flags & D_004EC530[2]) != 0,
                                    (flags & D_004EC530[4]) != 0, (flags & D_004EC530[3]) != 0)) {
                        func_L00_007700A8(D_002233A4->f48, slot, D_0021DFE8->f0[slot], second, first,
                                          D_0021DFE8->f10E[slot], D_0021DFE8->fA0[slot]);
                    }
                    break;
                }
                case 2:
                    if (has_ignored) {
                        func_L00_007716D8(ignored, id);
                    }
                    if (func_L00_00766A78(friends, id)) {
                        func_0011D920(name, D_00221628, func_0045E038(0xF98));
                    } else {
                        func_0011D920(name, D_00221628, func_0045E038(0xF99));
                    }
                    func_L00_00719A28(D_00220D14, name, D_00221620, 4, func_L00_00719EE8, 0, 0.6f, 0);
                    return 1;
                case 5: {
                    void *ctx;

                    func_0011AFC8(name, self->items[self->f230]->f18, 0xE);
                    name[0xE] = 0;
                    func_0011D920(text, func_0045E038(0x1034), name);
                    ctx = D_00220D14;
                    if (func_L00_00719A28(ctx, text, func_0045E038(0x1031), 3, func_L00_00719EE8, 0, 0.6f, 0) == 1) {
                        func_L00_00766C20(D_002233A4->f38, id);
                    }
                    return 1;
                }
                case 3:
                    if (has_friend) {
                        func_L00_00766C20(friends, id);
                    }
                    if (func_L00_00771528(ignored, id)) {
                        func_0011D920(name, D_00221628, func_0045E038(0xF9E));
                    } else {
                        func_0011D920(name, D_00221628, func_0045E038(0xF9F));
                    }
                    func_L00_00719A28(D_00220D14, name, D_00221620, 4, func_L00_00719EE8, 0, 0.6f, 0);
                    return 1;
                case 6: {
                    void *ctx;

                    func_0011AFC8(name, self->items[self->f230]->f18, 0xE);
                    name[0xE] = 0;
                    func_0011D920(text, func_0045E038(0x1034), name);
                    ctx = D_00220D14;
                    if (func_L00_00719A28(ctx, text, func_0045E038(0x1031), 3, func_L00_00719EE8, 0, 0.6f, 0) == yes) {
                        func_L00_007716D8(D_002233A4->f4C, id);
                    }
                    return 1;
                }
                case 4:
                    func_L00_0075B798(self, slot);
                    break;
                }
            }
        }
    } else if (self->f230 == 0x32) {
        func_L00_007647B0(0x93);
        self->f2B8 = 1;
        self->items[51]->vt->f20(self->items[51], 4, 0);
        self->items[50]->vt->f20(self->items[50], 2, 0);
    }
    return ret;
}
