#include "pal/menu_descriptor.h"
#include "names/pal/levels.h"

extern u8 D_L00_004C0570[];

extern s32 func_L00_00764D70(s32);

/* Build the eight sliders and their menu labels. */
Menu *func_L00_00767A58(Menu *self)
{
    ItemText title;
    ItemSlider slider0, slider1, slider2, slider3, slider4, slider5, slider6, slider7;
    ItemText label0, label1, label2;
    Desc d;
    Desc *dp;

    mp_screen_new(self);
    self->x58 = D_L00_004C0570;
    self->x23C = 12;
    self->x240 = 0x55000000;
    self->x24C = (u8 *)self + 0x27C;
    text_init(&title, self->x240 | 0x20, NULL);
    slider_init(&slider0, 0x14, 0, 0, self->x240 | 0x1F, func_L00_00764D70(0), 1.0f, 0x70B6AB9E);
    slider_init(&slider1, 0x13, 0, 0, self->x240 | 0x1E, func_L00_00764D70(1), 1.0f, 0x70B6AB9E);
    slider_init(&slider2, 0x12, 0, 0, self->x240 | 0x1D, func_L00_00764D70(2), 1.0f, 0x70B6AB9E);
    slider_init(&slider3, 0x11, 0, 0, self->x240 | 0x1C, func_L00_00764D70(3), 1.0f, 0x70B6AB9E);
    slider_init(&slider4, 0x10, 0, 0, self->x240 | 0x1B, func_L00_00764D70(4), 1.0f, 0x70B6AB9E);
    slider_init(&slider5, 0xF, 0, 0, self->x240 | 0x1A, func_L00_00764D70(5), 1.0f, 0x70B6AB9E);
    slider_init(&slider6, 0xE, 0, 0, self->x240 | 0x19, func_L00_00764D70(6), 1.0f, 0x70B6AB9E);
    slider_init(&slider7, 0xD, 0, 0, self->x240 | 0x18, func_L00_00764D70(7), 1.0f, 0x70B6AB9E);
    text_init(&label0, 0, func_0045E850(0x32CA));
    text_init(&label1, self->x240 | 0x17, func_0045E850(0x32CC));
    text_init(&label2, self->x240 | 0x16, func_0045E850(0x177));

    dp = &d;
    item_init(&dp->b, 0xFFFFFFFF, 0, 0);
    dp->x40 = -1;
    d.count = 12;
    d.items[0] = &title.b;
    d.items[1] = &slider0.b;
    d.items[2] = &slider1.b;
    d.items[3] = &slider2.b;
    d.items[4] = &slider3.b;
    d.items[5] = &slider4.b;
    d.items[6] = &slider5.b;
    d.items[7] = &slider6.b;
    d.items[8] = &slider7.b;
    d.items[9] = &label0.b;
    d.items[10] = &label1.b;
    d.items[11] = &label2.b;
    func_L00_0071EE50(self, dp);
    return self;
}
