#include "pal/menu_descriptor.h"

extern u8 D_L00_004BBAC8[];

/* Build the group selector and eight action buttons. */
Menu *func_L00_0072DAA8(Menu *self)
{
    ItemText title;

    func_L00_0071AEF0(self);
    self->x58 = D_L00_004BBAC8;
    self->x238 = 0xFFFFFFFF;
    self->x23C = 0x1C;
    self->x240 = 0x3D000000;
    self->x24C = (u8 *)self + 0x26C;
    text_init(&title, self->x240 | 0xE, NULL);
    {
        s32 ids[4] = { self->x240 | 12, self->x240 | 11, self->x240 | 10, self->x240 | 9 };
        ItemGroup group;
        Item button0, button1, button2, button3, button4, button5, button6, button7;
        Desc d;
        Desc *dp;

        group_init(&group, self->x240 | 3, 4, ids);
        button_init(&button0, 0xFFFFFFFF, 0, func_0045E850(0x102B));
        button_init(&button1, 0xFFFFFFFF, 0, func_0045E850(0x102C));
        button_init(&button2, 0xFFFFFFFF, 0, func_0045E850(0x102D));
        button_init(&button3, 0xFFFFFFFF, 0, func_0045E850(0x102E));
        button_init(&button4, 0xFFFFFFFF, 0, func_0045E850(0x102F));
        button_init(&button5, 0xFFFFFFFF, 0, func_0045E850(0xF5F));
        button_init(&button6, 0xFFFFFFFF, 0, func_0045E850(0xFE3));
        button_init(&button7, 0xFFFFFFFF, 0, func_0045E850(0x1030));

        dp = &d;
        item_init(&dp->b, 0xFFFFFFFF, 0, 0);
        dp->x40 = -1;
        d.count = 10;
        d.items[0] = &title.b;
        d.items[1] = &group.b;
        d.items[2] = &button0;
        d.items[3] = &button1;
        d.items[4] = &button2;
        d.items[5] = &button3;
        d.items[6] = &button4;
        d.items[7] = &button5;
        d.items[8] = &button6;
        d.items[9] = &button7;
        func_L00_0071EE50(self, dp);
    }
    self->x268 = 0;
    return self;
}
