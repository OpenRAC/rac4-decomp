#include "pal/menu_descriptor.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern u8 mp_four_toggle_screen_vtable[];

extern s32 mp_four_toggle_screen_label(s32);

/* Build the four sliders and their menu labels. */
Menu *mp_four_toggle_screen_construct(Menu *self)
{
    ItemText title;
    ItemSlider slider0, slider1, slider2, slider3;
    ItemText label0, label1, label2;
    Desc d;
    Desc *dp;

    mp_screen_new(self);
    self->x58 = mp_four_toggle_screen_vtable;
    self->x23C = 13;
    self->x240 = 0x55000000;
    self->x24C = (u8 *)self + 0x278;
    text_init(&title, self->x240 | 0x18, NULL);
    slider_init(&slider0, 0x10, 0, 0, self->x240 | 0x17, mp_four_toggle_screen_label(0), 1.0f, 0x70B6AB9E);
    slider_init(&slider1, 0xF, 0, 0, self->x240 | 0x16, mp_four_toggle_screen_label(1), 1.0f, 0x70B6AB9E);
    slider_init(&slider2, 0xE, 0, 0, self->x240 | 0x15, mp_four_toggle_screen_label(2), 1.0f, 0x70B6AB9E);
    slider_init(&slider3, 0xD, 0, 0, self->x240 | 0x14, mp_four_toggle_screen_label(3), 1.0f, 0x70B6AB9E);
    text_init(&label0, 0, text_get(0x32CB));
    text_init(&label1, self->x240 | 0x13, text_get(0x32CC));
    text_init(&label2, self->x240 | 0x12, text_get(0x177));

    dp = &d;
    item_init(&dp->b, 0xFFFFFFFF, 0, 0);
    dp->x40 = -1;
    d.count = 8;
    d.items[0] = &title.b;
    d.items[1] = &slider0.b;
    d.items[2] = &slider1.b;
    d.items[3] = &slider2.b;
    d.items[4] = &slider3.b;
    d.items[5] = &label0.b;
    d.items[6] = &label1.b;
    d.items[7] = &label2.b;
    mp_screen_create_widgets(self, dp);
    return self;
}
