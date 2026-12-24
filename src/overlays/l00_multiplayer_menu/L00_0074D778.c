#include "common.h"

typedef struct Item Item;
typedef struct {
    u8 _p0[0x18];
    s32 (*f18)(Item *, s32);
    u8 _p1C[4];
    s32 (*f20)(Item *, s32, s32);
    void (*f24)(Item *, s32, s32);
    u8 _p28[0x44 - 0x28];
    u32 (*f44)(Item *);
    u8 _p48[0x64 - 0x48];
    void (*f64)(Item *, u32);
    u8 _p68[0x88 - 0x68];
    void (*f88)(Item *, s32);
    s32 (*f8C)(Item *);
    s32 (*f90)(Item *);
    s32 (*f94)(Item *);
    u8 _p98[0xA4 - 0x98];
    void (*fA4)(Item *, s32);
    s32 (*fA8)(Item *);
    u8 _pAC[0xB4 - 0xAC];
    char *(*fB4)(Item *);
    u8 _pB8[0xE8 - 0xB8];
    void (*fE8)(Item *, char *);
} ItemVt;
struct Item {
    u8 _p0[0x18];
    char f18[0x40];
    ItemVt *vt;
    u8 _p5C[0x284 - 0x5C];
    char f284[0x350 - 0x284];
    s32 f350;
    u8 _p354[0x35C - 0x354];
    u8 f35C;
};

typedef struct {
    u8 _p0[0x5C];
    char f5C[0xB0 - 0x5C];
    Item *items[0x60];
    s32 f230;
    u8 _p234[0x240 - 0x234];
    s32 f240;
    u8 _p244[0x26C - 0x244];
    s32 f26C;
    s32 f270[0x134];
    Item *f740;
    u8 _p744[0x750 - 0x744];
    u8 f750;
    u8 _p751;
    u8 f752;
} Self;

typedef struct {
    u8 _p0[0x1C];
    s32 f1C;
} Ent;

typedef struct {
    s32 f0;
    s32 count;
    Ent **list;
} Group;

typedef struct {
    u8 f0;
    s32 f4;
    u8 _p8[0x28 - 8];
    Group groups[1];
} Room38;

typedef struct {
    u8 f0;
    s32 f4;
    u8 _p8[0x30 - 8];
    Group groups[1];
} Room4C;

typedef struct {
    s32 f0;
} Who;

typedef struct {
    u8 _p0[0x168];
    u8 f168;
} Obj60;

typedef struct {
    u8 _p0[0x34];
    Who *f34;
    Room38 *f38;
    u8 _p3C[0x4C - 0x3C];
    Room4C *f4C;
    u8 _p50[0x60 - 0x50];
    Obj60 *f60;
} Glob;

typedef struct {
    u8 _p0[0xA8];
    u8 fA8;
} Pop;

typedef struct {
    u8 _p0[0x94];
    u8 *f94;
    u8 _p98[0x108 - 0x98];
    Pop *f108;
    u8 _p10C[0x118 - 0x10C];
    s32 f118;
} Ctx;

typedef struct {
    s32 id;
    u8 f4;
    u8 _p5[0xC - 5];
    s32 fC;
    u8 _p10[0x2C - 0x10];
} Slot;

typedef struct {
    u8 v;
} Flag;

typedef struct {
    s32 s[4];
} Ids;

typedef struct {
    s32 s[2];
} Labels;

extern Ctx *D_00220D14;
extern char D_00221328[];
extern Ids D_00221330;
extern char D_00221340[];
extern Glob *D_002233A4;
extern s32 D_003B1720[];
extern Slot D_003B1738[];

extern void *func_0011A518(void *, s32, s32);
extern char *func_0011A9EC(char *, char *);
extern s32 func_0011AB04(char *);
extern char *func_0011AFC8(char *, char *, s32);
extern s32 func_0011D920(char *, char *, ...);
extern s32 func_00162868(u32);
extern s32 func_0045E038(s32);
extern s32 func_00504F68(s32, s32);
extern s32 func_L00_0069C340(s32, f32 *, f32 *);
extern s32 func_L00_0069D318(s32, char *);
extern s32 func_L00_007083C8(void);
extern void func_L00_00708FC0(void);
extern s32 func_L00_0070A2E0(char *, s32, s32);
extern s32 func_L00_0070C328(s32);
extern s32 func_L00_0070D508(void);
extern s32 func_L00_0070D6D0(s32);
extern s32 func_L00_0070E398(s32);
extern void func_L00_0070E588(void);
extern s32 func_L00_0070F878(s32);
extern s32 func_L00_00719A28(void *, s32, s32, s32, s32, s32, f32, s32);
extern s32 func_L00_00719AF0(void *, s32, s32, s32, f32, f32);
extern s32 func_L00_00719C68(void *, s32, s32 *, s32, s32, s32, s32);
extern s32 func_L00_0071B550(Self *, s32);
extern void func_L00_0071B8E8(Self *, s32, s32);
extern void func_L00_0071BA48(Self *, u32);
extern void func_L00_0071C038(Self *, s32, s32);
extern void func_L00_0072EF68(u8 *);
extern s16 func_L00_00741918(Item *);
extern char *func_L00_00741920(Item *);
extern void func_L00_00741990(Item *);
extern void func_L00_00741A40(Item *);
extern void func_L00_00741A70(Item *);
extern void func_L00_0074EA40(Self *);
extern void func_L00_0074EBE0(Self *);
extern void func_L00_007647B0(s32);
extern void func_L00_00764958(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_00766A78(Room38 *, s32);
extern s32 func_L00_00766C20(Room38 *, s32);
extern void func_L00_007716D8(Room4C *, s32);
extern s32 func_L00_00778CF8(Obj60 *, s32);

/* The message box that is open, if any. */
static inline Pop *open_box(Ctx *ctx) {
    Pop *box = ctx->f108;
    Pop *open = NULL;

    if (box != NULL) {
        open = (box->fA8 ^ 1) ? NULL : box;
    }
    return open;
}

/* The selected list of friends. */
static inline Group *friend_list(Room38 *p) {
    Group *g = 0;
    if (p->f0 != 0 && p->f4 >= 0) {
        g = &p->groups[p->f4];
    }
    return g;
}

/* The selected list of ignored players. */
static inline Group *ignore_list(Room4C *p) {
    Group *g = 0;
    if (p->f0 != 0 && p->f4 >= 0) {
        g = &p->groups[p->f4];
    }
    return g;
}

/* Whether a player is a friend. */
static inline u8 is_friend(Room38 *p, s32 id) {
    s32 found = 0;
    s32 i;
    Group *g = friend_list(p);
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
static inline u8 is_ignored(Room4C *p, s32 id) {
    s32 found = 0;
    s32 i;
    Group *g = ignore_list(p);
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

/* Whether the player himself is the host of the lobby. */
static inline u8 is_host(void) {
    Flag host;
    s32 id = D_002233A4->f34->f0;

    host.v = 0;
    if (id != -1) {
        host.v = id == D_003B1738[0].id;
    }
    return host.v;
}

/* Whether a player's number is a real one. */
static inline s32 is_valid(s32 id) {
    s32 valid = 0;

    if (id != -1) {
        valid = 1;
    }
    return valid;
}

/* Whether a player is in the lobby; -1 asks for any player. */
static inline u8 is_present(s32 id) {
    s32 there;

    if (id == -1) {
        there = is_valid(D_003B1738[0].id);
    } else {
        there = is_valid(func_L00_0070C328(id));
    }
    return there;
}

/* Whether a player in the lobby is ready. */
static inline u8 is_ready(s32 id) {
    Flag ready;
    s32 slot = func_L00_0070C328(id);

    ready.v = 0;
    if (slot != -1) {
        ready.v = D_003B1738[slot].f4 != 0;
    }
    return ready.v;
}

/* The connection of a player in the lobby, or -1. */
static inline s32 connection(s32 id) {
    s32 found = -1;
    s32 slot = func_L00_0070C328(id);

    if (slot != -1) {
        found = D_003B1738[slot].fC;
    }
    return found;
}

/* Passes a message to the text entry, which it closes when the entry is left or the text is sent. */
static inline s32 type_text(Self *s, s32 msg) {
    if (msg == 5) {
        s->f750 = 0;
        s->items[10]->vt->f20(s->items[10], 2, 0);
        s->items[9]->vt->f20(s->items[9], 4, 0);
        s->f230 = 9;
        func_L00_00741990(s->f740);
        s->items[9]->vt->fE8(s->items[9], D_00221328);
    } else {
        s32 used = s->f740->vt->f18(s->f740, msg);

        if (used == 0 && func_L00_00741918(s->f740) != 0) {
            s->items[9]->vt->fE8(s->items[9], D_00221328);
            if (func_0011AB04(func_L00_00741920(s->f740)) != 0) {
                func_L00_0070A2E0(func_L00_00741920(s->f740), 0, -1);
            }
            s->f750 = 0;
            s->items[10]->vt->f20(s->items[10], 2, 0);
            s->items[9]->vt->f20(s->items[9], 4, 0);
            s->f230 = 9;
            func_L00_00741990(s->f740);
        } else {
            if (s->f740->f35C != 0 || (used != 0 && msg != 1 && msg != 2 && msg != 3 && msg != 4)) {
                func_0011A9EC(s->f5C, s->f740->f284);
                s->items[9]->vt->fE8(s->items[9], s->f5C);
                func_L00_0071C038(s, 9, s->f240 | 0x1A);
            }
        }
    }
    return 1;
}

/* Handles a message of the lobby screen: the text entry, the menu of the player under the cursor, the buttons of the
 * host, scrolling and leaving. */
s32 func_L00_0074D778(Self *s, s32 msg) {
    Ctx *ctx = D_00220D14;
    Glob *g = D_002233A4;
    s32 ret = 0;
    Who *g34 = g->f34;
    Room38 *g38 = g->f38;
    Room4C *g4C = g->f4C;
    Obj60 *g60 = g->f60;
    s32 leave;
    s32 can_remove;
    s32 chosen;
    s32 last;
    s32 i;

    if (s->f752 != 0 || open_box(ctx) != NULL) {
        return 0;
    }
    if (!is_valid(D_003B1738[0].id)) {
        ctx->f118 = 0x2A;
    }
    if (is_host() && func_L00_0070D508() < 5) {
        s->items[11]->vt->f24(s->items[11], 4, 0);
    } else {
        s->items[11]->vt->f24(s->items[11], 3, 0);
    }
    func_L00_0074EA40(s);
    func_L00_0074EBE0(s);
    if (s->f230 != -1) {
        func_L00_0071BA48(s, s->items[s->f230]->vt->f44(s->items[s->f230]));
    } else {
        func_L00_0071BA48(s, -1);
    }
    func_00504F68(s->f240 | 0x4C, 1);
    if (s->f230 == 8) {
        s32 usable = 0;
        s32 row = s->items[8]->vt->fA8(s->items[8]);

        if (row >= 0 && row < s->f26C) {
            s32 id = s->f270[row];

            if (id != -1 && id != g34->f0) {
                usable = friend_list(g38) != 0;
            }
        }
        if (!usable) {
            func_00504F68(s->f240 | 0x4C, 0);
        }
    }
    can_remove = 0;
    chosen = -1;
    if (s->f230 == 8 && is_host() && s->items[8]->vt->f94(s->items[8]) > 0) {
        chosen = s->f270[s->items[8]->vt->fA8(s->items[8])];
        if (chosen != -1) {
            can_remove = chosen != g34->f0;
        }
    }
    if (can_remove) {
        func_L00_0069D318(s->f240 | 0x4D, (char *)func_0045E038(0x351B));
    } else {
        func_L00_0069D318(s->f240 | 0x4D, D_00221328);
    }
    last = -1;
    for (i = 0; i < 8; i++) {
        if (i < s->f26C) {
            s32 id = s->f270[i];

            if (is_present(id)) {
                if (last == id) {
                    s->items[i + 20]->vt->f24(s->items[i + 20], 1, 0);
                } else if (is_ready(s->f270[i])) {
                    s32 link = connection(s->f270[i]);

                    if (link != -1 && func_00162868(link)) {
                        s->items[i + 20]->vt->f64(s->items[i + 20], 0x706EC8FF);
                    } else {
                        s->items[i + 20]->vt->f64(s->items[i + 20], 0x386EC8FF);
                    }
                    s->items[i + 20]->vt->f24(s->items[i + 20], 2, 0);
                } else {
                    s->items[i + 20]->vt->f24(s->items[i + 20], 1, 0);
                }
            } else {
                s->items[i + 20]->vt->f24(s->items[i + 20], 1, 0);
            }
            last = id;
        } else {
            s->items[i + 20]->vt->f24(s->items[i + 20], 1, 0);
        }
    }
    leave = 0;
    {
        s32 first = s->items[7]->vt->f90(s->items[7]);
        s32 visible = s->items[7]->vt->f8C(s->items[7]);
        s32 total = s->items[7]->vt->f94(s->items[7]);
        s32 id = s->f240;

        func_L00_00764958(first, visible, total, id | 0x3E, id | 0x3F, id | 0x3D, id | 0x3C, id | 0x3A);
    }
    if (D_003B1720[0] != 0 && s->f750 == 0) {
        if (func_L00_007083C8() != 0) {
            func_L00_00741A40(s->f740);
        } else {
            func_L00_00741A70(s->f740);
        }
        s->f750 = 1;
        s->items[10]->vt->f20(s->items[10], 4, 0);
        s->items[9]->vt->f20(s->items[9], 2, 0);
        s->f230 = 10;
    }

    if (s->f230 == 10 && s->f750 != 0 && open_box(ctx) == NULL) {
        ret = type_text(s, msg);
    } else if (msg == 5) {
        if (is_host()) {
            if (func_L00_00719A28(ctx, func_0045E038(0x30FB), func_0045E038(0x310D), 3, 0, 0, 0.6f, 0) == 1) {
                func_L00_0070E588();
                leave = 1;
            }
        } else {
            if (func_L00_00719A28(ctx, func_0045E038(0x30FD), func_0045E038(0x310E), 0x14, 0, 0, 0.6f, 0) == 4) {
                func_L00_0070F878(1);
                leave = 1;
            }
        }
        ret = 1;
    } else if (msg == 7) {
        if (s->f230 == 11) {
            f32 x, y;
            s32 id;

            func_L00_0069C340(s->f240 | 0x49, &x, &y);
            id = func_L00_00719AF0(ctx, func_0045E038(0xFD0), 0, 0, x, y);
            s->f740->f350 = 0x3F;
            if (id != -1) {
                func_L00_0070D6D0(id);
            }
            ret = 1;
        } else if (s->f230 == 15) {
            if (func_L00_00719A28(ctx, func_0045E038(0x30FD), func_0045E038(0x310E), 0x14, 0, 0, 0.6f, 0) == 4) {
                func_L00_0070F878(1);
                leave = 1;
            }
            ret = 1;
        } else if (s->f230 == 12) {
            ret = 1;
            func_L00_007647B0(0x36);
            ctx->f118 = 0xF;
        } else if (s->f230 == 13) {
            ret = 1;
            func_L00_0072EF68(ctx->f94);
            func_L00_007647B0(0x35);
            ctx->f118 = 0xC;
        } else if (s->f230 == 14) {
            if (func_L00_00719A28(ctx, func_0045E038(0x30FB), func_0045E038(0x310D), 3, 0, 0, 0.6f, 0) == 1) {
                func_L00_0070E588();
                leave = 1;
            }
            ret = 1;
        } else if (s->f230 == 8) {
            if (s->items[8]->vt->f94(s->items[8]) > 0) {
                s32 n = 0;
                s32 id = s->f270[s->items[8]->vt->fA8(s->items[8])];
                Labels labels;

                {
                    Labels tmp;

                    tmp.s[0] = func_0045E038(0x3427);
                    tmp.s[1] = func_0045E038(0x3429);
                    labels = tmp;
                }
                {
                    s32 list[4];
                    Ids types;
                    char name[0x10];

                    func_0011A518(list, 0, 0x10);
                    types = D_00221330;
                    if (id != -1 && id != g34->f0) {
                        if (friend_list(g38) != 0) {
                            Ctx *c;
                            s32 r;

                            if (is_friend(g38, id)) {
                                list[n] = labels.s[1];
                                types.s[n] = 1;
                                n++;
                            } else {
                                list[n] = labels.s[0];
                                types.s[n] = 0;
                                n++;
                            }
                            c = D_00220D14;
                            r = func_L00_00719C68(c, func_0045E038(0x342B), list, n, 0, 0, 1);
                            if (r != -1) {
                                switch (types.s[r]) {
                                case 0:
                                    if (is_ignored(g4C, id)) {
                                        func_L00_007716D8(g4C, id);
                                    }
                                    if (func_L00_00766A78(g38, id)) {
                                        func_0011D920(name, D_00221340, func_0045E038(0xF98));
                                    } else {
                                        func_0011D920(name, D_00221340, func_0045E038(0xF99));
                                    }
                                    func_L00_00719A28(ctx, (s32)name, (s32)D_00221328, 4, 0, 0, 0.6f, 0);
                                    break;
                                case 1: {
                                    char text[0x60];

                                    func_0011AFC8(name, s->items[s->f230]->f18, 0xE);
                                    name[0xE] = 0;
                                    func_0011D920(text, (char *)func_0045E038(0x1034), name);
                                    if (func_L00_00719A28(ctx, (s32)text, func_0045E038(0x1031), 3, 0, 0, 0.6f, 0) == 1) {
                                        func_L00_00766C20(g38, id);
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
        } else if (s->f230 == 9) {
            s->f750 = 1;
            s->items[10]->vt->f20(s->items[10], 4, 0);
            s->items[9]->vt->f20(s->items[9], 2, 0);
        }
    } else if (msg == 8 && can_remove) {
        char text[0x100];

        func_0011D920(text, (char *)func_0045E038(0x3111), s->items[8]->vt->fB4(s->items[8]));
        if (func_L00_00719A28(ctx, func_0045E038(0x3102), (s32)text, 3, 0, 0, 0.6f, 0) == 1) {
            func_L00_0070E398(chosen);
        }
        ret = 1;
    } else if (is_host()) {
        if (s->f230 >= 11) {
            if (s->f230 < 15) {
                s32 next = s->f230;
                s32 sound = 0;

                if (msg == 3) {
                    next--;
                    if (next < 11) {
                        next = 14;
                    }
                    sound = 0x9D;
                } else if (msg == 4) {
                    next++;
                    if (next >= 15) {
                        next = 11;
                    }
                    sound = 0x9D;
                } else if (msg == 1) {
                    next = 9;
                } else if (msg == 2) {
                    next = 8;
                }
                if (next != s->f230) {
                    func_L00_007647B0(sound);
                    func_L00_0071B8E8(s, next, 0);
                    return 1;
                }
            }
        }
    }

    if (s->f750 == 0) {
        if (msg == 11) {
            s32 row = s->items[7]->vt->fA8(s->items[7]) - 1;
            s32 first = s->items[7]->vt->f90(s->items[7]) - 1;

            s->items[7]->vt->fA4(s->items[7], row);
            s->items[7]->vt->f88(s->items[7], first);
            s->items[6]->vt->fA4(s->items[6], row);
            s->items[6]->vt->f88(s->items[6], first);
        } else if (msg == 12) {
            s32 row = s->items[7]->vt->fA8(s->items[7]) + 1;
            s32 first = s->items[7]->vt->f90(s->items[7]) + 1;

            s->items[7]->vt->fA4(s->items[7], row);
            s->items[7]->vt->f88(s->items[7], first);
            s->items[6]->vt->fA4(s->items[6], row);
            s->items[6]->vt->f88(s->items[6], first);
        }
    }
    if (leave) {
        s32 next = 0x2A;
        s32 done = 0;

        g60->f168 = 0;
        do {
            if (func_L00_00778CF8(g60, 0) == 0) {
                if (func_L00_00719A28(ctx, func_0045E038(0x2ED6), func_0045E038(0x3633), 0x28, 0, 0, 0.6f, 0) == 0x20) {
                    s->f752 = 1;
                    next = 0xE;
                    func_L00_00708FC0();
                    done = 1;
                }
            } else {
                done = 1;
            }
        } while (!done);
        ctx->f118 = next;
    }
    if (ret == 0) {
        ret = func_L00_0071B550(s, msg);
    }
    return ret;
}
