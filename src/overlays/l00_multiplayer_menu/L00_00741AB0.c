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

typedef struct ItemList {
    Item b;
    s32 msg2;
    s32 count;
    const char **opts;
    s32 x4C;
} ItemList;

typedef struct ItemSlider {
    Item b;
    s32 msg2;
    s32 x44;
    s32 x48;
    f32 x4C;
    s32 x50;
    f32 x54;
    s32 x58;
    u8 pad5C[4];
} ItemSlider;

typedef struct ItemNumber {
    Item b;
    s32 msg2;
    s32 value;
    s32 low;
    s32 high;
    s32 step;
    s32 text54;
    s32 x58;
    s32 x5C;
    u8 x60;
} ItemNumber;

typedef struct ItemTable {
    Item b;
    s32 count;
    s32 *ids;
    s32 *names;
    s32 *values;
    s32 x50;
    s32 x54;
    s32 x58;
    s32 x5C;
} ItemTable;

typedef struct Menu {
    u8 pad0[0x58];
    void *x58;
    u8 pad5C[0x238 - 0x5C];
    u32 x238;
    s32 x23C;
    s32 x240;
    u8 pad244[0x24C - 0x244];
    void *x24C;
    u8 pad250[0x2A0 - 0x250];
    u8 x2A0[0x14];
    u8 x2B4[4];
    u8 x2B8;
    u8 pad2B9[3];
    u8 x2BC[4];
} Menu;

extern void *func_L00_0071AEF0(void *);
extern void func_L00_0071ADF0(void *, u32, s32, char *);
extern void func_L00_0071AE38(void *, u32, s32, s32, s32, s32);
extern void func_L00_0071AFE8(Menu *, Desc *);
extern s32 func_L00_00764248(void);
extern s32 *func_L00_007642F8(void);
extern s32 func_L00_00764C28(void);
extern s32 *func_L00_00764C30(void);
extern s32 func_L00_00764D50(void);
extern s32 func_L00_00764D58(s32);
extern s32 func_L00_00764E60(void);
extern const char *func_0045E038(s32 id);
extern void func_0011A518(void *, s32, s32);
extern void func_00160870(void);
extern u8 D_004BD9F0[];

static inline s32 entry_id(Menu *self, s32 row)
{
    return self->x240 | row;
}

static inline void item_init(Item *it, u32 id, s32 msg, const char *text)
{
    it->type = -1;
    func_L00_0071ADF0(it, id, msg, (char *)text);
}

static inline void text_init(ItemText *p, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(&p->b, 0xFFFFFFFF, 0, 0, msg2, (s32)text2);
}

/* The constructor clears the slider before the page fills it in. */
static inline void slider_clear(ItemSlider *p)
{
    p->msg2 = 0;
    p->x44 = 0;
    p->x48 = 0;
    p->x4C = 0;
    p->x50 = 0;
    p->x54 = 0;
    p->x58 = 0;
}

static inline void slider_init(ItemSlider *p, u32 id, s32 msg, const char *text, s32 msg2, s32 x44, f32 scale, s32 x58)
{
    item_init(&p->b, id, msg, text);
    slider_clear(p); /* FAKEMATCH: dead stores, all set again below; they leave no code, but cse2 flushes its table after 1000 insns and they move that place to the seventh item. */
    p->b.type = 3;
    p->msg2 = msg2;
    p->x44 = x44;
    p->x48 = 0;
    p->x50 = 0;
    p->x4C = scale;
    p->x54 = scale;
    p->x58 = x58;
}

static inline void button_init(Item *p, u32 id, s32 msg, const char *text)
{
    item_init(p, id, msg, text);
    p->type = 0;
}

static inline void list_init(ItemList *p, u32 id, s32 msg, const char *text, s32 msg2, s32 count, const char **opts, s32 x4C)
{
    item_init(&p->b, id, msg, text);
    p->msg2 = msg2;
    p->b.type = 2;
    p->count = count;
    p->opts = opts;
    p->x4C = x4C;
}

static inline void number_init(ItemNumber *p, u32 id, s32 msg, const char *text, s32 msg2, s32 value, s32 low, s32 high, s32 step, s32 text54)
{
    item_init(&p->b, id, msg, text);
    p->b.type = 8;
    p->msg2 = msg2;
    p->value = value;
    p->low = low;
    p->high = high;
    p->step = step;
    p->text54 = text54;
    p->x5C = -1;
    p->x58 = -1;
    p->x60 = 0;
}

static inline void table_init(ItemTable *p, s32 count, s32 *names, s32 *ids, s32 *values)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->b.type = 5;
    p->count = count;
    p->ids = ids;
    p->names = names;
    p->values = values;
    p->x50 = 0;
    p->x54 = 0;
    p->x58 = 0;
    p->x5C = 0;
}

static inline void desc_init(Desc *p)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->x40 = -1;
}

/* Build the game rules screen: title, limits, the rule lists and numbers,
   a ten-row table and the buttons, forty items in all. */
Menu *func_L00_00741AB0(Menu *self)
{
    ItemSlider slider;
    ItemText title;
    ItemList list0;
    ItemList list1;
    ItemNumber number0;

    func_L00_0071AEF0(self);
    self->x58 = D_004BD9F0;
    self->x238 = 0xFFFFFFFF;
    self->x23C = 0xB;
    self->x240 = 0x3E000000;
    self->x24C = self->x2BC;

    slider_init(&slider, 0x2C, 0, 0, 0x3E00002B, func_L00_00764E60(), 1.0f, 0x70B6AB9E);
    text_init(&title, entry_id(self, 0x49), NULL);
    list_init(&list0, 0x24, entry_id(self, 0x47), func_0045E038(0x2EA3), entry_id(self, 0x3D), func_L00_00764C28(), (const char **)func_L00_00764C30(), 0);
    list_init(&list1, 0x25, entry_id(self, 0x48), func_0045E038(0xFE9), entry_id(self, 0x3E), func_L00_00764248(), (const char **)func_L00_007642F8(), 0);
    number_init(&number0, 0xFFFFFFFF, 0, func_0045E038(0x3516), 0, 0, 0, 30, 5, 0x1328);
    {
        const char *names2[3] = { func_0045E038(0xF3F), func_0045E038(0xF3E), func_0045E038(0x34B8) };
        ItemList list3;

        list_init(&list3, 0xFFFFFFFF, 0, func_0045E038(0x351A), 0, 3, names2, 1);
    {
        const char *names3[2] = { func_0045E038(0xF3F), func_0045E038(0xF3E) };
        ItemList list4;

        list_init(&list4, 0x23, entry_id(self, 0x46), func_0045E038(0xF41), entry_id(self, 0x3C), 2, names3, 1);
    {
        const char *names4[3] = { func_0045E038(0xF3F), func_0045E038(0xF3E), func_0045E038(0x311A) };
        ItemList list5;

        list_init(&list5, 0x22, entry_id(self, 0x45), func_0045E038(0x2EC5), entry_id(self, 0x3B), 3, names4, 1);
    {
        const char *names5[3] = { func_0045E038(0xF2C), func_0045E038(0x3487), func_0045E038(0x3488) };
        ItemList list6;
        ItemList list7;
        ItemList list8;
        ItemNumber number1;
        ItemNumber number2;
        ItemNumber number3;
        ItemNumber number4;

        list_init(&list6, 0xFFFFFFFF, 0, func_0045E038(0x3486), 0, 3, names5, 0);
        list_init(&list7, 0xFFFFFFFF, 0, func_0045E038(0x341F), 0, 2, names3, 0);
        list_init(&list8, 0xFFFFFFFF, 0, func_0045E038(0x3420), 0, 2, names3, 0);
        number_init(&number1, 0xFFFFFFFF, 0, func_0045E038(0x3421), 0, 15, 5, 15, 5, -1);
        number_init(&number2, 0x21, entry_id(self, 0x44), func_0045E038(0x2EE2), entry_id(self, 0x3A), 70, 10, 500, 10, -1);
        number_init(&number3, 0x20, entry_id(self, 0x43), func_0045E038(0x2EA4), entry_id(self, 0x39), 30, 0, 120, 15, -1);
        number_init(&number4, 0x1F, entry_id(self, 0x42), func_0045E038(0x2EA5), entry_id(self, 0x38), 5, 0, 10, 1, -1);
    {
        const char *names6[2] = { func_0045E038(0x311B), func_0045E038(0x311C) };
        ItemList list9;

        list_init(&list9, 0x1E, entry_id(self, 0x41), func_0045E038(0x311D), entry_id(self, 0x37), 2, names6, 0);
    {
        const char *names7[3] = { func_0045E038(0x1328), func_0045E038(0x311E), func_0045E038(0x311F) };
        ItemList list10;
        ItemNumber number5;
        ItemList list11;
        ItemList list12;
        ItemNumber number6;
        ItemList list13;
        ItemList list14;
        ItemList list15;
        ItemNumber number7;
        ItemNumber number8;
        ItemList list16;
        ItemList list17;
        ItemNumber number9;
        ItemNumber number10;

        list_init(&list10, 0x1D, entry_id(self, 0x40), func_0045E038(0x3120), entry_id(self, 0x36), 3, names7, 0);
        number_init(&number5, 0x21, entry_id(self, 0x44), func_0045E038(0x2EC4), entry_id(self, 0x3A), 10, 0, 50, 5, 0x1328);
        list_init(&list11, 0x20, entry_id(self, 0x43), func_0045E038(0x3512), entry_id(self, 0x39), 2, names3, 0);
        list_init(&list12, 0x20, entry_id(self, 0x43), func_0045E038(0x2EC6), entry_id(self, 0x39), 2, names3, 0);
        number_init(&number6, 0x21, entry_id(self, 0x44), func_0045E038(0x2EC1), entry_id(self, 0x3A), 3, 0, 10, 1, 0x1328);
        list_init(&list13, 0x20, entry_id(self, 0x43), func_0045E038(0x2EC2), entry_id(self, 0x39), 2, names3, 0);
        list_init(&list14, 0x1F, entry_id(self, 0x42), func_0045E038(0x2EC3), entry_id(self, 0x38), 2, names3, 1);
        list_init(&list15, 0x1E, entry_id(self, 0x41), func_0045E038(0x3121), entry_id(self, 0x37), 2, names3, 1);
        number_init(&number7, 0x21, entry_id(self, 0x44), func_0045E038(0x2EC9), entry_id(self, 0x3A), 60, 0, 300, 30, 0x1328);
        number_init(&number8, 0x20, entry_id(self, 0x43), func_0045E038(0x2ECA), entry_id(self, 0x39), 0, 0, 180, 30, -1);
        list_init(&list16, 0x1F, entry_id(self, 0x42), func_0045E038(0x2EC6), entry_id(self, 0x38), 2, names3, 0);
        list_init(&list17, 0x1E, entry_id(self, 0x41), func_0045E038(0x3122), entry_id(self, 0x37), 2, names3, 0);
        number_init(&number9, 0x1D, entry_id(self, 0x40), func_0045E038(0x3123), entry_id(self, 0x36), 0, 0, 75, 25, -1);
        number_init(&number10, 0x21, entry_id(self, 0x44), func_0045E038(0x2EC4), entry_id(self, 0x3A), 10, 0, 30, 5, 0x1328);
    {
        const char *names8[3] = { func_0045E038(0x3487), func_0045E038(0x3517), func_0045E038(0x3518) };
        ItemList list18;

        list_init(&list18, 0xFFFFFFFF, 0, func_0045E038(0x2ECB), 0, 3, names8, 0);
    {
        const char *names9[4] = { func_0045E038(0xF3F), func_0045E038(0x3513), func_0045E038(0xF2C), func_0045E038(0x3514) };
        ItemList list19;

        list_init(&list19, 0xFFFFFFFF, 0, func_0045E038(0x3519), 0, 4, names9, 2);
    {
        s32 ids[10] = { 0x25, 0x24, 0x23, 0x22, 0x21, 0x20, 0x1F, 0x1E, 0x1D, 0x1C };
        s32 rows[10] = { entry_id(self, 0x48), entry_id(self, 0x47), entry_id(self, 0x46), entry_id(self, 0x45), entry_id(self, 0x44), entry_id(self, 0x43), entry_id(self, 0x42), entry_id(self, 0x41), entry_id(self, 0x40), entry_id(self, 0x3F) };
        s32 values[10] = { entry_id(self, 0x3E), entry_id(self, 0x3D), entry_id(self, 0x3C), entry_id(self, 0x3B), entry_id(self, 0x3A), entry_id(self, 0x39), entry_id(self, 0x38), entry_id(self, 0x37), entry_id(self, 0x36), entry_id(self, 0x35) };
        ItemTable table;
        Item button0;
        Item button1;
        Item button2;
        ItemText text0;
        ItemText text1;
        ItemText text2;
        ItemText text3;
        Desc desc;

        table_init(&table, 10, rows, ids, values);
        button_init(&button0, 0x10, entry_id(self, 0x34), func_0045E038(0x2EA7));
        button_init(&button1, 0xB, entry_id(self, 0x33), func_0045E038(0xF41));
        button_init(&button2, 6, entry_id(self, 0x32), func_0045E038(0x23F2));
        text_init(&text0, entry_id(self, 0x31), func_0045E038(0xFE5));
        text_init(&text1, entry_id(self, 0x30), func_0045E038(0x132B));
        text_init(&text2, entry_id(self, 0x2F), func_0045E038(0x124));
        text_init(&text3, entry_id(self, 0x2E), func_0045E038(0xCD5));

        desc_init(&desc);
        desc.count = 40;
        desc.items[0] = &title.b;
        desc.items[1] = &slider.b;
        desc.items[2] = &list0.b;
        desc.items[3] = &list1.b;
        desc.items[4] = &number0.b;
        desc.items[5] = &list3.b;
        desc.items[6] = &list4.b;
        desc.items[7] = &list5.b;
        desc.items[8] = &list6.b;
        desc.items[9] = &list7.b;
        desc.items[10] = &list8.b;
        desc.items[11] = &number1.b;
        desc.items[12] = &number2.b;
        desc.items[13] = &number3.b;
        desc.items[14] = &number4.b;
        desc.items[15] = &list9.b;
        desc.items[16] = &list10.b;
        desc.items[17] = &number5.b;
        desc.items[18] = &list11.b;
        desc.items[19] = &list12.b;
        desc.items[20] = &number6.b;
        desc.items[21] = &list13.b;
        desc.items[22] = &list14.b;
        desc.items[23] = &list15.b;
        desc.items[24] = &number7.b;
        desc.items[25] = &number8.b;
        desc.items[26] = &list16.b;
        desc.items[27] = &list17.b;
        desc.items[28] = &number9.b;
        desc.items[29] = &number10.b;
        desc.items[30] = &list18.b;
        desc.items[31] = &list19.b;
        desc.items[32] = &table.b;
        desc.items[33] = &button0;
        desc.items[34] = &button1;
        desc.items[35] = &button2;
        desc.items[36] = &text0.b;
        desc.items[37] = &text1.b;
        desc.items[38] = &text2.b;
        desc.items[39] = &text3.b;
        func_00160870();
        func_L00_0071AFE8(self, &desc);
        self->x2B8 = 1;
        func_0011A518(self->x2A0, 0, sizeof(self->x2A0));
        {
        s32 i;
        s32 j;

        for (i = 0; i < func_L00_00764D50(); i++) {
            self->x2A0[func_L00_00764D58(i)] = 1;
        }
        for (j = 0; j < 4; j++) {
            self->x2B4[j] = 1;
        }
        }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    return self;
}
