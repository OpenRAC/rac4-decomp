#include "common.h"

typedef struct Item Item;
typedef struct {
    u8 _p0[0x18];
    s32 (*f18)(Item *, s32);
    u8 _p1C[4];
    s32 (*f20)(Item *, s32, s32);
    void (*f24)(Item *, s32, s32);
    u8 _p28[0x44 - 0x28];
    s32 (*f44)(Item *);
    u8 _p48[0x88 - 0x48];
    void (*f88)(Item *, s32);
    s32 (*f8C)(Item *);
    s32 (*f90)(Item *);
    s32 (*f94)(Item *);
    u8 _p98[0xA4 - 0x98];
    void (*fA4)(Item *, s32);
    s32 (*fA8)(Item *);
    u8 _pAC[0xE8 - 0xAC];
    void (*fE8)(Item *, char *);
} ItemVt;
struct Item {
    u8 _p0[0x18];
    char f18[0x40];
    ItemVt *vt;
    u8 _p5C[0x284 - 0x5C];
    char f284[0x35C - 0x284];
    u8 f35C;
};

typedef struct {
    u8 _p0[0x5C];
    char f5C[0xB0 - 0x5C];
    Item *items[0x60];
    s32 f230;
    u8 _p234[0x238 - 0x234];
    u32 f238;
    u8 _p23C[0x240 - 0x23C];
    s32 f240;
    u8 _p244[0x26C - 0x244];
    s32 f26C;
    s32 f270[0x980];
    Item *f2870;
    u8 _p2874[0x2880 - 0x2874];
    u8 f2880;
    u8 _p2881;
    u8 f2882;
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
    u8 _p0[0x108];
    Pop *f108;
    u8 _p10C[0x118 - 0x10C];
    s32 f118;
} Ctx;

typedef struct {
    s32 s[4];
} Ids;

extern Ctx *D_00220DD4;
extern char D_00220F98[];
extern Ids D_00220FA0;
extern char D_00220FB0[];
extern Glob *D_002234A4;
extern s32 D_003B1720[];

extern void *func_0011A518(void *, s32, s32);
extern void func_0011A9EC(char *, char *);
extern s32 func_0011AB04(char *);
extern char *func_0011AFC8(char *, char *, s32);
extern s32 func_0011D920(char *, char *, ...);
extern s32 func_0045E850(s32);
extern s32 func_L00_0070C188(void);
extern void func_L00_0070CDA8(void);
extern s32 func_L00_0070E0C8(char *, s32, s32);
extern s32 func_L00_0071D890(void *, s32, s32, s32, s32, s32, f32, s32);
extern s32 func_L00_0071DAD0(void *, s32, s32 *, s32, s32, s32, s32);
extern s32 func_L00_0071F3B8(Self *, s32);
extern void func_L00_0071F8B0(Self *, u32);
extern void func_L00_0071FEA0(Self *, s32, s32);
extern void func_L00_0072D1C0(Self *);
extern void func_L00_0072D360(Self *);
extern s16 func_L00_00746148(Item *);
extern char *func_L00_00746150(Item *);
extern void func_L00_007461E0(Item *);
extern void func_L00_00746290(Item *);
extern void func_L00_007462C0(Item *);
extern void func_L00_00769968(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_0076BA88(Room38 *, s32);
extern s32 func_L00_0076BC30(Room38 *, s32);
extern s32 func_L00_00776538(Room4C *, s32);
extern s32 func_L00_007766E8__pal(Room4C *, s32);
extern s32 func_L00_0077E0D0(Obj60 *, s32);

/* The open message box, if there is one. */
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

/* Passes a message to the text entry, which it closes when the entry is left or the text is sent. */
static inline s32 type_text(Self *s, s32 msg) {
    if (msg == 5) {
        s->f2880 = 0;
        s->items[10]->vt->f20(s->items[10], 2, 0);
        s->items[9]->vt->f20(s->items[9], 4, 0);
        s->f230 = 9;
        func_L00_0071F8B0(s, s->items[9]->vt->f44(s->items[9]));
        func_L00_007461E0(s->f2870);
        s->items[9]->vt->fE8(s->items[9], D_00220F98);
    } else {
        s32 used = s->f2870->vt->f18(s->f2870, msg);

        if (used == 0 && func_L00_00746148(s->f2870) != 0) {
            s->items[9]->vt->fE8(s->items[9], D_00220F98);
            if (func_0011AB04(func_L00_00746150(s->f2870)) != 0) {
                func_L00_0070E0C8(func_L00_00746150(s->f2870), 0, -1);
            }
            s->f2880 = 0;
            s->items[10]->vt->f20(s->items[10], 2, 0);
            s->items[9]->vt->f20(s->items[9], 4, 0);
            s->f230 = 9;
            func_L00_0071F8B0(s, s->items[9]->vt->f44(s->items[9]));
            func_L00_007461E0(s->f2870);

        } else {
            if (s->f2870->f35C != 0 || (used != 0 && msg != 1 && msg != 2 && msg != 3 && msg != 4)) {
                func_0011A9EC(s->f5C, s->f2870->f284);
                s->items[9]->vt->fE8(s->items[9], s->f5C);
                func_L00_0071FEA0(s, 9, s->f240 | 4);
            }
        }
    }
    return 1;
}

/* Handles a message of the chat screen: the text entry, the menu of the player under the cursor (friend or ignore),
 * scrolling and leaving. */
s32 func_L00_0072C330(Self *s, s32 msg) {
    Ctx *ctx;
    s32 ret;
    Glob *g;
    Who *g34;
    Obj60 *g60;
    Room38 *g38;
    Room4C *g4C;
    s32 leave;

    if (open_box(D_00220DD4) != NULL) {
        s->f230 = -1;
        s->f238 = 0xFFFFFFFF;
    }
    ret = 0;
    ctx = D_00220DD4;
    if (s->f2882 != 0) {
        if (open_box(ctx) == NULL) {
            s->f2882 = 0;
            ctx->f118 = 0x1B;
            return 1;
        }
    }
    g = D_002234A4;
    g34 = g->f34;
    g38 = g->f38;
    g4C = g->f4C;
    g60 = g->f60;
    func_L00_0072D1C0(s);
    func_L00_0072D360(s);
    s->items[12]->vt->f24(s->items[12], 2, 0);
    if (s->f230 == 8) {
        s32 usable = 0;
        s32 row = s->items[8]->vt->fA8(s->items[8]);

        if (row >= 0 && row < s->f26C) {
            s32 id = s->f270[row];

            if (id != -1 && id != g34->f0) {
                if (friend_list(g38) != 0 || ignore_list(g4C) != 0) {
                    usable = 1;
                }
            }
        }
        if (!usable) {
            s->items[12]->vt->f24(s->items[12], 1, 0);
        }
    }
    leave = 0;
    {
        s32 first = s->items[7]->vt->f90(s->items[7]);
        s32 visible = s->items[7]->vt->f8C(s->items[7]);
        s32 total = s->items[7]->vt->f94(s->items[7]);
        s32 id = s->f240;

        func_L00_00769968(first, visible, total, id | 0x1E, id | 0x1F, id | 0x1D, id | 0x1C, id | 0x1A);
    }
    {
        s32 first = s->items[8]->vt->f90(s->items[8]);
        s32 visible = s->items[8]->vt->f8C(s->items[8]);
        s32 total = s->items[8]->vt->f94(s->items[8]);
        s32 id = s->f240;

        func_L00_00769968(first, visible, total, id | 0xB, id | 0xC, id | 0xA, id | 9, id | 7);
    }
    if (D_003B1720[0] != 0 && s->f2880 == 0) {
        if (func_L00_0070C188() != 0) {
            func_L00_00746290(s->f2870);
        } else {
            func_L00_007462C0(s->f2870);
        }
        s->f2880 = 1;
        s->items[10]->vt->f20(s->items[10], 4, 0);
        s->items[9]->vt->f20(s->items[9], 2, 0);
        s->f230 = 10;
    }

    if (s->f230 == 10 && s->f2880 == 1 && open_box(ctx) == NULL) {
        ret = type_text(s, msg);
    } else if (msg == 5) {
        leave = 1;
        ret = 1;
    } else if (msg == 7) {
        if (s->f230 == 8) {
            if (s->items[8]->vt->f94(s->items[8]) > 0) {
                s32 n = 0;
                s32 id = s->f270[s->items[8]->vt->fA8(s->items[8])];
                Ids labels;

                {
                    Ids tmp;

                    tmp.s[0] = func_0045E850(0x3427);
                    tmp.s[1] = func_0045E850(0x3428);
                    tmp.s[2] = func_0045E850(0x3429);
                    tmp.s[3] = func_0045E850(0x342A);
                    labels = tmp;
                }
                {
                    s32 list[4];
                    Ids types;
                    char name[0x10];

                    func_0011A518(list, 0, 0x10);
                    types = D_00220FA0;
                    if (id != -1 && id != g34->f0) {
                        s32 friend = 0;
                        s32 ignored = 0;

                        if (friend_list(g38) != 0) {
                            if (is_friend(g38, id)) {
                                list[n] = labels.s[2];
                                types.s[n] = 2;
                                friend = 1;
                                n++;
                            } else {
                                list[n] = labels.s[0];
                                types.s[n] = 0;
                                n++;
                            }
                        }
                        if (ignore_list(g4C) != 0) {
                            if (is_ignored(g4C, id)) {
                                list[n] = labels.s[3];
                                types.s[n] = 3;
                                n++;
                                ignored = 1;
                            } else {
                                list[n] = labels.s[1];
                                types.s[n] = 1;
                                n++;
                            }
                        }
                        if (n > 0) {
                            Ctx *c = D_00220DD4;
                            s32 r = func_L00_0071DAD0(c, func_0045E850(0x342B), list, n, 0, 0, 1);

                            if (r != -1) {
                                switch (types.s[r]) {
                                case 0:
                                    if (ignored) {
                                        func_L00_007766E8__pal(g4C, id);
                                    }
                                    if (func_L00_0076BA88(g38, id)) {
                                        func_0011D920(name, D_00220FB0, func_0045E850(0xF98));
                                    } else {
                                        func_0011D920(name, D_00220FB0, func_0045E850(0xF99));
                                    }
                                    func_L00_0071D890(ctx, (s32)name, (s32)D_00220F98, 4, 0, 0, 0.6f, 0);
                                    break;
                                case 2: {
                                    char text[0x60];

                                    func_0011AFC8(name, s->items[s->f230]->f18, 0xE);
                                    name[0xE] = 0;
                                    func_0011D920(text, (char *)func_0045E850(0x1034), name);
                                    if (func_L00_0071D890(ctx, (s32)text, func_0045E850(0x1031), 3, 0, 0, 0.6f, 0) == 1) {
                                        func_L00_0076BC30(g38, id);
                                    }
                                    break;
                                }
                                case 1:
                                    if (friend) {
                                        func_L00_0076BC30(g38, id);
                                    }
                                    if (func_L00_00776538(g4C, id)) {
                                        func_0011D920(name, D_00220FB0, func_0045E850(0xF9E));
                                    } else {
                                        func_0011D920(name, D_00220FB0, func_0045E850(0xF9F));
                                    }
                                    func_L00_0071D890(ctx, (s32)name, (s32)D_00220F98, 4, 0, 0, 0.6f, 0);
                                    break;
                                case 3: {
                                    char text[0xA0];

                                    func_0011AFC8(name, s->items[s->f230]->f18, 0xE);
                                    name[0xE] = 0;
                                    func_0011D920(text, (char *)func_0045E850(0x1034), name);
                                    if (func_L00_0071D890(ctx, (s32)text, func_0045E850(0x1031), 3, 0, 0, 0.6f, 0) == 1) {
                                        func_L00_007766E8__pal(g4C, id);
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
            s->f2880 = 1;
            s->items[10]->vt->f20(s->items[10], 4, 0);
            s->items[9]->vt->f20(s->items[9], 2, 0);
        }
    }

    if (s->f2880 == 0) {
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
    if (s->f230 != -1) {
        func_L00_0071F8B0(s, s->items[s->f230]->vt->f44(s->items[s->f230]));
    } else {
        func_L00_0071F8B0(s, -1);
    }
    if (leave) {
        s32 done = 0;
        s32 saved;

        g60->f168 = 0;
        do {
            saved = func_L00_0077E0D0(g60, 0);
            if (saved == 0) {
                if (func_L00_0071D890(ctx, func_0045E850(0x2ED6), func_0045E850(0x3770), 0x28, 0, 0, 0.6f, 0) == 0x20) {
                    func_L00_0070CDA8();
                    done = 1;
                }
            } else {
                done = 1;
            }
        } while (!done);
        if (saved) {
            ctx->f118 = 0x2A;
        } else {
            ctx->f118 = 0xE;
        }
    }
    if (ret == 0) {
        ret = func_L00_0071F3B8(s, msg);
    }
    return ret;
}
