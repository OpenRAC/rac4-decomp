#include "common.h"

typedef struct Item {
    s32 type;
    u32 id;
    s32 msg;
    char text[0x34];
} Item;

typedef struct ItemChoice {
    Item b;
    s32 msg2;
    u8 x44;
    u8 pad45[0x10C - 0x45];
    s32 n;
    u8 x110;
    u8 x111;
    u8 x112;
} ItemChoice;

typedef struct ItemList {
    Item b;
    s32 msg2;
    s32 count;
    const char **opts;
    s32 x4C;
} ItemList;

typedef struct ItemRange {
    Item b;
    s32 msg2;
    s32 x44;
    s32 x48;
    s32 x4C;
    s32 x50;
} ItemRange;

typedef struct ItemToggle {
    Item b;
    s32 msg2;
    char on[8];
    char off[8];
} ItemToggle;

typedef struct ItemSep {
    Item b;
    s32 msg2;
    s32 x44;
    u8 x48;
} ItemSep;

typedef struct ItemText {
    Item b;
    s32 msg2;
    char text2[0xC8];
} ItemText;

typedef struct Desc {
    Item b;
    s32 x40;
    s32 count;
    Item *items[96];
} Desc;

typedef struct Menu {
    u8 pad0[0x58];
    void *x58;
    u8 pad5C[0x23C - 0x5C];
    s32 x23C;
    s32 x240;
    u8 pad244[0x24C - 0x244];
    void *x24C;
} Menu;

extern void *func_L00_0071AEF0(Menu *);
extern void func_L00_0071ADF0(Item *, u32, s32, const char *);
extern void func_L00_0071AE38(Item *, u32, s32, const char *, s32, const char *);
extern void func_L00_0071AFE8(Menu *, Desc *);
extern const char *func_0045E038(s32 id);
extern char *func_0011AFC8(char *, const char *, s32);
extern u8 D_004BF288[];

static inline void item_init(Item *it, u32 id, s32 msg, const char *text)
{
    it->type = -1;
    func_L00_0071ADF0(it, id, msg, text);
}

static inline void choice_init(ItemChoice *p, u32 id, s32 msg, const char *text, s32 msg2, s32 n, s32 f0, s32 f1, s32 f2)
{
    item_init(&p->b, id, msg, text);
    p->msg2 = msg2;
    p->b.type = 0xB;
    p->x44 = 0;
    p->n = n;
    p->x110 = f0;
    p->x111 = f1;
    p->x112 = f2;
}

static inline void list_init(ItemList *p, u32 id, s32 msg, const char *text, s32 msg2, s32 count, const char **opts)
{
    item_init(&p->b, id, msg, text);
    p->msg2 = msg2;
    p->b.type = 2;
    p->count = count;
    p->opts = opts;
    p->x4C = 0;
}

static inline void range_init(ItemRange *p, u32 id, s32 msg, const char *text, s32 msg2, s32 x44, s32 x48, s32 x4C, s32 x50)
{
    item_init(&p->b, id, msg, text);
    p->msg2 = msg2;
    p->b.type = 9;
    p->x44 = x44;
    p->x48 = x48;
    p->x4C = x4C;
    p->x50 = x50;
}

static inline void toggle_init(ItemToggle *p, u32 id, s32 msg, const char *text, s32 msg2, const char *on, const char *off)
{
    item_init(&p->b, id, msg, text);
    p->b.type = 1;
    p->msg2 = msg2;
    if (on != NULL) {
        func_0011AFC8(p->on, on, 7);
    } else {
        func_0011AFC8(p->on, func_0045E038(0x102C), 7);
    }
    if (off != NULL) {
        func_0011AFC8(p->off, off, 7);
    } else {
        func_0011AFC8(p->off, func_0045E038(0x102B), 7);
    }
}

static inline void toggle2_init(ItemToggle *p, u32 id, s32 msg, const char *text, s32 msg2)
{
    item_init(&p->b, id, msg, text);
    p->b.type = 1;
    p->msg2 = msg2;
    func_0011AFC8(p->on, func_0045E038(0x102C), 7);
    func_0011AFC8(p->off, func_0045E038(0x102B), 7);
}

static inline void choice2_init(ItemChoice *p, u32 id, s32 msg, const char *text, s32 msg2, s32 n, s32 f0, s32 f1, s32 f2)
{
    item_init(&p->b, id, msg, text);
    p->msg2 = msg2;
    p->x110 = f0;
    p->b.type = 0xB;
    p->x44 = 0;
    p->n = n;
    p->x111 = f1;
    p->x112 = f2;
}

static inline void sep_init(ItemSep *p, s32 msg2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->msg2 = msg2;
    p->b.type = 4;
    p->x44 = -1;
    p->x48 = 0;
}

static inline void text_init(ItemText *p, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(&p->b, 0xFFFFFFFF, 0, 0, msg2, text2);
}

Menu *func_L00_00751C28(Menu *self)
{
    ItemChoice A;

    func_L00_0071AEF0(self);
    self->x58 = D_004BF288;
    self->x23C = 0x1F;
    self->x240 = 0x4E000000;
    self->x24C = (u8 *)self + 0x288;

    choice_init(&A, 0x12, self->x240 | 0x36, func_0045E038(0xF5C), self->x240 | 0x28, 0xE, 0, 1, 0);
    {
        const char *o1[3] = { func_0045E038(0xF2A), func_0045E038(0xF2B), func_0045E038(0xF29) };
        ItemList B;

        list_init(&B, 0x11, self->x240 | 0x35, func_0045E038(0x112), self->x240 | 0x27, 3, o1);
    {
        const char *o2[2] = { func_0045E038(0xF2D), func_0045E038(0xF2C) };
        ItemList C;

        list_init(&C, 0x10, self->x240 | 0x34, func_0045E038(0x242C), self->x240 | 0x26, 2, o2);
    {
        const char *o3[2] = { func_0045E038(0xF2D), func_0045E038(0xF2C) };
        ItemList D;
        ItemRange E;
        ItemToggle F;

        list_init(&D, 0xF, self->x240 | 0x33, func_0045E038(0x242D), self->x240 | 0x25, 2, o3);
        range_init(&E, 0xE, self->x240 | 0x32, func_0045E038(0x2EB2), self->x240 | 0x24, 1, 0, 0x40, 4);
        toggle_init(&F, 0xD, self->x240 | 0x31, func_0045E038(0x149), self->x240 | 0x23, func_0045E038(0xF3F), func_0045E038(0xF3E));
    {
        ItemToggle G;
        ItemChoice H;

        toggle_init(&G, 0xC, self->x240 | 0x30, func_0045E038(0x10CD), self->x240 | 0x22, NULL, NULL);
        choice2_init(&H, 0xB, self->x240 | 0x2F, func_0045E038(0xF5D), self->x240 | 0x21, 0x10, 1, 1, 0);
    {
        const char *o4[3] = { func_0045E038(0x2EDF), func_0045E038(0x10C2), func_0045E038(0x10CC) };
        ItemList I;
        ItemToggle J;
        ItemList K;
        ItemRange L;
        ItemSep N;
        ItemText O, P, Q, R;
        Desc d;
        Desc *dp;

        list_init(&I, 0xA, self->x240 | 0x2E, func_0045E038(0x10CB), self->x240 | 0x20, 3, o4);
        toggle2_init(&J, 9, self->x240 | 0x2D, func_0045E038(0x10CE), self->x240 | 0x1F);
        list_init(&K, 8, self->x240 | 0x2C, func_0045E038(0x1632), self->x240 | 0x1E, 0, NULL);
        range_init(&L, 7, self->x240 | 0x2B, func_0045E038(0x2437), self->x240 | 0x1D, 0x400, 0, 0x400, 0x40);
        sep_init(&N, self->x240 | 0x3);
        text_init(&O, self->x240 | 0x1B, func_0045E038(0x1923));
        text_init(&P, self->x240 | 0x1A, func_0045E038(0x1256));
        text_init(&Q, self->x240 | 0x19, func_0045E038(0x124));
        text_init(&R, self->x240 | 0x18, func_0045E038(0x100));

        dp = &d;
        item_init(&dp->b, 0xFFFFFFFF, 0, 0);
        dp->x40 = -1;
        d.count = 0x11;
        d.items[0] = &A.b;
        d.items[1] = &B.b;
        d.items[2] = &C.b;
        d.items[3] = &D.b;
        d.items[4] = &E.b;
        d.items[5] = &F.b;
        d.items[6] = &G.b;
        d.items[7] = &H.b;
        d.items[8] = &I.b;
        d.items[9] = &J.b;
        d.items[10] = &K.b;
        d.items[11] = &L.b;
        d.items[12] = &N.b;
        d.items[13] = &O.b;
        d.items[14] = &P.b;
        d.items[15] = &Q.b;
        d.items[16] = &R.b;
        func_L00_0071AFE8(self, dp);
    }
    }
    }
    }
    }
    return self;
}
