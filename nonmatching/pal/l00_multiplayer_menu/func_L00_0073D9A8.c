/* Not matched: PAL SCES_532.85.
 * BYTES 15/780 (12 words differ).
 * Register allocation tie: retail keeps the hoisted count 6 in s5 and the type-7 select item (sp+0x150) in s4 and
 * stores the count through the item pointer; ours swaps s4/s5 and folds that store to sp+0x198.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0073D9A8 nonmatching/pal/l00_multiplayer_menu/func_L00_0073D9A8.c --diff
 */
#include "common.h"

typedef struct Item {
    s32 type;
    u32 id;
    s32 msg;
    char text[0x34];
} Item;

typedef struct ItemText {
    Item b;
    s32 msg2;
    char text2[0xC8];
} ItemText;

typedef struct ItemSelect {
    Item b;
    s32 *msgs;
    s32 *ids;
    s32 count;
    s32 x4C;
    s32 x50;
    s32 x54;
    s32 x58;
    s32 x5C;
    s32 x60;
    s32 x64;
} ItemSelect;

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
    u8 pad250[0x260 - 0x250];
    u8 x260;
    u8 pad261[0x378 - 0x261];
    char names1[64][15];
    char *list1[64];
    u8 pad838[0x944 - 0x838];
    char names2[64][15];
    char *list2[64];
    u8 padE04[0xE64 - 0xE04];
    f32 xE64;
    f32 xE68;
} Menu;

extern void *func_L00_0071ED58(Menu *);
extern void func_L00_0071EC58(Item *, u32, s32, const char *);
extern void func_L00_0071ECA0(Item *, u32, s32, const char *, s32, const char *);
extern void func_L00_0071EE50(Menu *, Desc *);
extern const char *func_0045E850(s32 id);
extern u8 D_004BCED0[];

static inline void item_init(Item *it, u32 id, s32 msg, const char *text)
{
    it->type = -1;
    func_L00_0071EC58(it, id, msg, text);
}

static inline void text_init(ItemText *p, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    func_L00_0071ECA0(&p->b, 0xFFFFFFFF, 0, 0, msg2, text2);
}

static inline void select_init(ItemSelect *p, s32 *msgs, s32 *ids, s32 count)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->b.type = 7;
    p->msgs = msgs;
    p->ids = ids;
    p->count = count;
    p->x4C = 0;
    p->x50 = 0;
    p->x54 = 0;
    p->x58 = 0;
    p->x5C = 0;
    p->x60 = -1;
    p->x64 = 0;
}

#define X(k) (self->x240 | (k))
#define L(k) func_0045E850(k)

Menu *func_L00_0073D9A8(Menu *self)
{
    s32 n = 6;
    ItemText A;
    s32 i;

    func_L00_0071ED58(self);
    self->x58 = D_004BCED0;
    self->x23C = 0x1E;
    self->x240 = 0x55000000;
    self->x24C = (u8 *)self + 0xE6C;

    text_init(&A, X(0x22), 0);
    {
    s32 msgs[6] = { X(0x20), X(0x1F), X(0x1E), X(0x1D), X(0x1C), X(0x1B) };
    s32 ids[6] = { 0x14, 0x13, 0x12, 0x11, 0x10, 0xF };
    ItemSelect B;
    ItemText C;
    ItemText D;
    Desc desc;
    Desc *list;
    select_init(&B, msgs, ids, n);
    text_init(&C, X(0x1A), L(0x23C6));
    text_init(&D, X(0x17), L(0x23C1));

    list = &desc;
    item_init(&list->b, 0xFFFFFFFF, 0, 0);
    list->x40 = -1;
    desc.count = 4;
    desc.items[1] = &B.b;
    desc.items[2] = &C.b;
    desc.items[3] = &D.b;
    desc.items[0] = &A.b;
    func_L00_0071EE50(self, list);
    }
    self->x260 = 0;
    for (i = 0; i < 64; i++) {
        self->list2[i] = self->names2[i];
    }
    for (i = 0; i < 64; i++) {
        self->list1[i] = self->names1[i];
    }
    self->xE64 = self->xE68 = -1.0f;
    return self;
}
