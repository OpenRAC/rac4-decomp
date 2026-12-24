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

extern void *func_L00_0071AEF0(void *arg0);
extern void func_L00_0071ADF0(void *arg0, u32 arg1, s32 arg2, char *arg3);
extern void func_L00_0071AE38(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, s32 text_b);
extern void func_L00_0071AFE8(Menu *, Desc *);
extern const char *func_0045E038(s32 id);
extern u8 D_L00_004BE090[];

static inline void item_init(Item *it, u32 id, s32 msg, char *text)
{
    it->type = -1;
    func_L00_0071ADF0(it, id, msg, text);
}

static inline void label_init(ItemText *p, u32 id, s32 msg, const char *text, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(&p->b, id, msg, (s32)text, msg2, (s32)text2);
}

static inline void text_init(ItemText *p, s32 msg2, const char *text2)
{
    label_init(p, 0xFFFFFFFF, 0, 0, msg2, text2);
}

/* Set up the menu object, build its 23 text items on the stack and hand them to func_L00_0071AFE8. */
Menu *func_L00_00746898(Menu *self)
{
    ItemText T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10, T11, T12, T13, T14, T15, T16, T17, T18, T19, T20, T21, T22;
    Desc d;
    Desc *dp;

    func_L00_0071AEF0(self);
    self->x58 = D_L00_004BE090;
    self->x238 = 0xFFFFFFFF;
    self->x240 = 0x52000000;
    self->x23C = 23;
    self->x24C = (u8 *)self + 0x29C;

    text_init(&T0, self->x240 | 0x28, "");
    text_init(&T1, self->x240 | 0x27, "");
    text_init(&T2, self->x240 | 0x16, func_0045E038(0x2418));
    text_init(&T3, self->x240 | 0x15, func_0045E038(0x3018));
    text_init(&T4, self->x240 | 0x14, func_0045E038(0x3019));
    text_init(&T5, self->x240 | 0x13, func_0045E038(0x342C));
    text_init(&T6, self->x240 | 0x12, func_0045E038(0x23C1));
    text_init(&T7, self->x240 | 0x25, "");
    text_init(&T8, self->x240 | 0x21, "");
    text_init(&T9, self->x240 | 0x1D, "");
    text_init(&T10, self->x240 | 0x19, "");
    text_init(&T11, self->x240 | 0x24, "");
    text_init(&T12, self->x240 | 0x20, "");
    text_init(&T13, self->x240 | 0x1C, "");
    text_init(&T14, self->x240 | 0x18, "");
    text_init(&T15, self->x240 | 0x26, func_0045E038(0x301A));
    text_init(&T16, self->x240 | 0x22, func_0045E038(0x301B));
    text_init(&T17, self->x240 | 0x1E, func_0045E038(0x301C));
    text_init(&T18, self->x240 | 0x1A, func_0045E038(0x301D));
    text_init(&T19, self->x240 | 0x23, "");
    text_init(&T20, self->x240 | 0x1F, "");
    text_init(&T21, self->x240 | 0x1B, "");
    text_init(&T22, self->x240 | 0x17, "");

    dp = &d;
    item_init(&dp->b, 0xFFFFFFFF, 0, 0);
    dp->x40 = -1;
    d.count = 23;
    d.items[0] = &T0.b;
    d.items[1] = &T1.b;
    d.items[2] = &T2.b;
    d.items[3] = &T3.b;
    d.items[4] = &T4.b;
    d.items[5] = &T5.b;
    d.items[6] = &T6.b;
    d.items[7] = &T7.b;
    d.items[8] = &T8.b;
    d.items[9] = &T9.b;
    d.items[10] = &T10.b;
    d.items[11] = &T11.b;
    d.items[12] = &T12.b;
    d.items[13] = &T13.b;
    d.items[14] = &T14.b;
    d.items[15] = &T15.b;
    d.items[16] = &T16.b;
    d.items[17] = &T17.b;
    d.items[18] = &T18.b;
    d.items[19] = &T19.b;
    d.items[20] = &T20.b;
    d.items[21] = &T21.b;
    d.items[22] = &T22.b;
    func_L00_0071AFE8(self, dp);
    return self;
}
