/* cflags: -O2 -G8 */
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
    u8 pad250[0x18];
    u8 x268;
} Menu;

extern void *func_L00_0071AEF0(void *);
extern void func_L00_0071ADF0(void *, u32, s32, char *);
extern void func_L00_0071AE38(void *, u32, s32, s32, s32, s32);
extern void func_L00_0071AFE8(Menu *, Desc *);
extern const char *func_0045E038(s32 id);

static inline void item_init(Item *it, u32 id, s32 msg, const char *text)
{
    it->type = -1;
    func_L00_0071ADF0(it, id, msg, (char *)text);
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

static inline void slider_init(ItemSlider *p, u32 id, s32 msg, const char *text, s32 msg2, s32 x44, f32 scale, s32 x58)
{
    item_init(&p->b, id, msg, text);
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

typedef struct {
    Item b;
    s32 msg;
    s32 count;
    s32 *ids;
    s32 x4C, x50;
} ItemGroup;

static inline void group_init(ItemGroup *p, s32 msg, s32 count, s32 *ids)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->b.type = 12;
    p->msg = msg;
    p->count = count;
    p->ids = ids;
    p->x4C = 0;
    p->x50 = 0;
}

typedef struct ItemPick {
    Item b;
    s32 *msgs;
    s32 *ids;
    s32 count;
    s32 x4C;
    s32 x50;
    const char *text2;
    s32 x58;
    s32 x5C;
    s32 x60;
    s32 x64;
    s32 x68;
} ItemPick;

static inline void pick_init(ItemPick *p, s32 *msgs, s32 *ids, s32 count, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->b.type = 7;
    p->msgs = msgs;
    p->ids = ids;
    p->count = count;
    p->text2 = text2;
    p->x4C = 0;
    p->x50 = 0;
    p->x58 = 0;
    p->x5C = 0;
    p->x60 = -1;
    p->x64 = 0;
}

extern u8 D_L00_004BA7E8[];

typedef struct {
    ItemText text;
    s32 length;
    u8 flags[3];
} ItemEdit;

static inline void edit_init(ItemEdit *p, u32 id, s32 msg, const char *text, s32 msg2, s32 length)
{
    item_init(&p->text.b, id, msg, text);
    p->text.b.type = 11;
    p->text.msg2 = msg2;
    p->text.text2[0] = 0;
    p->flags[0] = 0;
    p->length = length;
    p->flags[1] = 0;
    p->flags[2] = 0;
}

/* Construct the three selectors, editable field and action. */
Menu *func_L00_0071EF40(Menu *self)
{
    ItemText title;
    func_L00_0071AEF0(self);
    self->x58 = D_L00_004BA7E8;
    self->x238 = 0xFFFFFFFF;
    self->x240 = 0x37000000;
    self->x23C = 7;
    self->x24C = (u8 *)self + 0x1344;
    text_init(&title, self->x240 | 0x45, func_0045E038(0x1001));
    {
        s32 ids1[4] = { 0x26, 0x25, 0x24, 0x23 };
        s32 msgs1[4] = { self->x240 | 0x43, self->x240 | 0x42, self->x240 | 0x41, self->x240 | 0x40 };
        ItemPick first;
        ItemText label1;

        pick_init(&first, msgs1, ids1, 4, func_0045E038(0x1021));
        text_init(&label1, self->x240 | 0x44, func_0045E038(0x1002));
        {
            s32 ids2[4] = { 0x15, 0x14, 0x13, 0x12 };
            s32 msgs2[4] = { self->x240 | 0x3B, self->x240 | 0x3A, self->x240 | 0x39, self->x240 | 0x38 };
            ItemPick second;
            ItemText label2;

            pick_init(&second, msgs2, ids2, 4, func_0045E038(0x1022));
            text_init(&label2, self->x240 | 0x37, func_0045E038(0x1003));
            {
                s32 ids3[3] = { 0x10, 0xF, 0xE };
                s32 msgs3[3] = { self->x240 | 0x36, self->x240 | 0x35, self->x240 | 0x34 };
                ItemPick third;
                ItemEdit edit;
                Item button;
                Desc d;
                Desc *dp;

                pick_init(&third, msgs3, ids3, 3, func_0045E038(0x1023));
                edit_init(&edit, 0x20, self->x240 | 0x3E, func_0045E038(0xFCA), self->x240 | 0x3D, 16);
                item_init(&button, 0x1F, self->x240 | 0x3C, func_0045E038(0xFDA));
                button.type = 0;
                dp = &d;
                item_init(&dp->b, 0xFFFFFFFF, 0, 0);
                dp->x40 = -1;
                d.count = 8;
                d.items[0] = &title.b;
                d.items[1] = &first.b;
                d.items[2] = &label1.b;
                d.items[3] = &second.b;
                d.items[4] = &label2.b;
                d.items[5] = &third.b;
                d.items[6] = &edit.text.b;
                d.items[7] = &button;
                func_L00_0071AFE8(self, dp);
            }
        }
    }
    return self;
}
