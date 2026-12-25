#include "common.h"
#include "pal/menu_descriptor.h"
#include "names/pal/levels.h"

extern u8 D_L00_004BD510[];
extern s32 func_L00_00764E60(void);

/* Construct the two sliders, eight-way selector and detail labels. */
Menu *func_L00_00742590(Menu *s)
{
    ItemSlider slider;
    ItemText title;
    ItemSlider icon;
    ItemText heading;

    mp_screen_new(s);
    s->x58 = D_L00_004BD510;
    s->x23C = 4;
    s->x240 = 0x34000000;
    s->x24C = (u8 *)s + 0x370;
    slider_init(&slider, 0x35, 0, NULL, 0x34000034, func_L00_00764E60(), 1.0f, 0x70B6AB9E);
    text_init(&title, s->x240 | 0x5F, "");
    slider_init(&icon, 0x42, 0, NULL, s->x240 | 0x42, 0x7571, 1.0f, 0x70B6AB9E);
    text_init(&heading, s->x240 | 0x5E, func_0045E850(0xFC2));
    {
        s32 messages[8] = {
            s->x240 | 0x5C, s->x240 | 0x5B, s->x240 | 0x5A, s->x240 | 0x59,
            s->x240 | 0x58, s->x240 | 0x57, s->x240 | 0x56, s->x240 | 0x55
        };
        s32 ids[8] = {47, 46, 45, 44, 43, 42, 40, 39};
        ItemPick pick;
        Item first, second, third;
        ItemText subtitle, a, b, c, d, e, f, g, h, i, j;
        ItemText k, l, m, n, o, p;
        Desc desc;
        Desc *dp;

        pick_init(&pick, messages, ids, 8, func_0045E850(0x1328));
        button_init(&first, 0x1B, s->x240 | 0x54, func_0045E850(0xF90));
        button_init(&second, 0x17, s->x240 | 0x53, func_0045E850(0xFC1));
        button_init(&third, 0x13, s->x240 | 0x51, func_0045E850(0x10ED));
        text_init(&subtitle, s->x240 | 0x5D, func_0045E850(0xF68));
        label_init(&a, 17, s->x240 | 0x50, func_0045E850(0xF8A), s->x240 | 0x46, NULL);
        label_init(&b, 16, s->x240 | 0x4F, func_0045E850(0x10FC), s->x240 | 0x45, NULL);
        label_init(&c, 15, s->x240 | 0x4E, func_0045E850(0x1322), s->x240 | 0x44, NULL);
        label_init(&d, 14, s->x240 | 0x4D, func_0045E850(0x1101), s->x240 | 0x43, NULL);
        label_init(&e, 13, s->x240 | 0x4C, func_0045E850(0x160B), s->x240 | 0x41, NULL);
        label_init(&f, 12, s->x240 | 0x4B, func_0045E850(0x12A4), s->x240 | 0x40, NULL);
        label_init(&g, 11, s->x240 | 0x4A, func_0045E850(0x1334), s->x240 | 0x3F, NULL);
        label_init(&h, 10, s->x240 | 0x49, func_0045E850(0x1335), s->x240 | 0x3E, NULL);
        label_init(&i, 9, s->x240 | 0x48, func_0045E850(0x1336), s->x240 | 0x3D, NULL);
        label_init(&j, 8, s->x240 | 0x47, func_0045E850(0x1337), s->x240 | 0x3C, NULL);
        label_init(&k, 0xFFFFFFFF, 0, func_0045E850(0x133E), 0, NULL);
        label_init(&l, 0xFFFFFFFF, s->x240 | 0x3B, "", 0, NULL);
        label_init(&m, 0xFFFFFFFF, s->x240 | 0x3A, func_0045E850(0x3124), 0, NULL);
        label_init(&n, 0xFFFFFFFF, s->x240 | 0x39, "", 0, NULL);
        label_init(&o, 0xFFFFFFFF, s->x240 | 0x38, func_0045E850(0x124), 0, NULL);
        text_init(&p, s->x240 | 0x37, func_0045E850(0xCD5));
        dp = &desc;
        item_init(&dp->b, 0xFFFFFFFF, 0, NULL);
        dp->x40 = -1;
        desc.count = 25;
        desc.items[0] = &slider.b;
        desc.items[1] = &title.b;
        desc.items[2] = &icon.b;
        desc.items[3] = &heading.b;
        desc.items[4] = &pick.b;
        desc.items[5] = &first;
        desc.items[6] = &second;
        desc.items[7] = &third;
        desc.items[8] = &subtitle.b;
        desc.items[9] = &a.b;
        desc.items[10] = &b.b;
        desc.items[11] = &c.b;
        desc.items[12] = &d.b;
        desc.items[13] = &e.b;
        desc.items[14] = &f.b;
        desc.items[15] = &g.b;
        desc.items[16] = &h.b;
        desc.items[17] = &i.b;
        desc.items[18] = &j.b;
        desc.items[19] = &k.b;
        desc.items[20] = &l.b;
        desc.items[21] = &m.b;
        desc.items[22] = &n.b;
        desc.items[23] = &o.b;
        desc.items[24] = &p.b;
        func_L00_0071EE50(s, dp);
    }
    return s;
}
