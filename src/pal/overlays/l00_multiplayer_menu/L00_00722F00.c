#include "pal/menu_descriptor.h"

extern u8 D_L00_004BA8E8[];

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
Menu *func_L00_00722F00(Menu *self)
{
    ItemText title;
    func_L00_0071AEF0(self);
    self->x58 = D_L00_004BA8E8;
    self->x238 = 0xFFFFFFFF;
    self->x240 = 0x37000000;
    self->x23C = 7;
    self->x24C = (u8 *)self + 0x1344;
    text_init(&title, self->x240 | 0x45, func_0045E850(0x1001));
    {
        s32 ids1[4] = { 0x26, 0x25, 0x24, 0x23 };
        s32 msgs1[4] = { self->x240 | 0x43, self->x240 | 0x42, self->x240 | 0x41, self->x240 | 0x40 };
        ItemPick first;
        ItemText label1;

        pick_init(&first, msgs1, ids1, 4, func_0045E850(0x1021));
        text_init(&label1, self->x240 | 0x44, func_0045E850(0x1002));
        {
            s32 ids2[4] = { 0x15, 0x14, 0x13, 0x12 };
            s32 msgs2[4] = { self->x240 | 0x3B, self->x240 | 0x3A, self->x240 | 0x39, self->x240 | 0x38 };
            ItemPick second;
            ItemText label2;

            pick_init(&second, msgs2, ids2, 4, func_0045E850(0x1022));
            text_init(&label2, self->x240 | 0x37, func_0045E850(0x1003));
            {
                s32 ids3[3] = { 0x10, 0xF, 0xE };
                s32 msgs3[3] = { self->x240 | 0x36, self->x240 | 0x35, self->x240 | 0x34 };
                ItemPick third;
                ItemEdit edit;
                Item button;
                Desc d;
                Desc *dp;

                pick_init(&third, msgs3, ids3, 3, func_0045E850(0x1023));
                edit_init(&edit, 0x20, self->x240 | 0x3E, func_0045E850(0xFCA), self->x240 | 0x3D, 16);
                item_init(&button, 0x1F, self->x240 | 0x3C, func_0045E850(0xFDA));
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
                func_L00_0071EE50(self, dp);
            }
        }
    }
    return self;
}
