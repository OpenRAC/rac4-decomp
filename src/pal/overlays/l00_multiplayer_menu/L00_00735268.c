#include "common.h"

typedef struct Item {
    s32 type;
    u32 id;
    s32 msg;
    char text[0x34];
} Item;

typedef struct ItemSep {
    Item b;
    s32 msg2;
    s32 x44;
    u8 x48;
} ItemSep;

typedef struct ItemList {
    Item b;
    s32 msg2;
    s32 count;
    s32 *opts;
    s32 x4C;
    s32 x50;
} ItemList;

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
    u8 pad5C[0x238 - 0x5C];
    u32 x238;
    s32 x23C;
    s32 x240;
    u8 pad244[0x24C - 0x244];
    void *x24C;
} Menu;

extern void *func_L00_0071AEF0(void *);
extern void func_L00_0071ADF0(Item *, u32, s32, char *);
extern void func_L00_0071AE38(void *, u32, s32, s32, s32, s32);
extern void func_L00_0071EE50(void *, Desc *);
extern const char *func_0045E850(s32);
extern u8 D_004BC348[];
extern char D_002210A8[];

static inline void item_init(Item *it, u32 id, s32 msg, char *text)
{
    it->type = -1;
    func_L00_0071ADF0(it, id, msg, text);
}

static inline void text_init(ItemText *p, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(&p->b, 0xFFFFFFFF, 0, 0, msg2, (s32)text2);
}

static inline void sep_init(ItemSep *p, s32 msg2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->msg2 = msg2;
    p->b.type = 4;
    p->x44 = -1;
    p->x48 = 0;
}

static inline void list_init(ItemList *p, u32 id, s32 msg, char *text, s32 msg2, s32 count, s32 *opts)
{
    item_init(&p->b, id, msg, text);
    p->msg2 = msg2;
    p->b.type = 0xC;
    p->count = count;
    p->opts = opts;
    p->x4C = 0;
    p->x50 = 0;
}

/* Sets up the menu header, then builds a separator, a five-id list, five text items and the descriptor of seven. */
Menu *func_L00_00735268(Menu *self)
{
    ItemSep A;

    func_L00_0071AEF0(self);
    self->x58 = D_004BC348;
    self->x238 = 0xFFFFFFFF;
    self->x23C = 0x10;
    self->x240 = 0x5A000000;
    self->x24C = (u8 *)self + 0x260;

    sep_init(&A, 0);
    {
        s32 ids[5] = {
            self->x240 | 0x1B, self->x240 | 0x1A, self->x240 | 0x19, self->x240 | 0x18, self->x240 | 0x17,
        };
        ItemList B;
        ItemText C, D, E, F, G;
        Desc d;
        Desc *dp;

        list_init(&B, 0xFFFFFFFF, 0, 0, self->x240 | 0xB, 5, ids);
        text_init(&C, self->x240 | 0x16, func_0045E850(0x1259));
        text_init(&D, self->x240 | 0x15, func_0045E850(0x125B));
        text_init(&E, self->x240 | 0x14, D_002210A8);
        text_init(&F, self->x240 | 0x13, func_0045E850(0x125D));
        text_init(&G, self->x240 | 0x12, func_0045E850(0x177));

        dp = &d;
        item_init(&dp->b, 0xFFFFFFFF, 0, 0);
        dp->x40 = -1;
        d.count = 7;
        d.items[0] = &A.b;
        d.items[1] = &B.b;
        d.items[2] = &C.b;
        d.items[3] = &D.b;
        d.items[4] = &E.b;
        d.items[5] = &F.b;
        d.items[6] = &G.b;
        func_L00_0071EE50(self, dp);
    }
    return self;
}
