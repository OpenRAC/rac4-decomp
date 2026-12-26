#include "common.h"
#include "pal/menu_descriptor.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern u8 mp_clan_screen_vtable[];
extern char mp_clan_empty_label_l00[];
extern s32 func_L00_00764E60(void);

/* Construct the profile screen and its six-option selector. */
Menu *mp_clan_screen_new(Menu *s)
{
    ItemSlider slider;
    ItemText title, a, b;

    mp_screen_new(s);
    s->x58 = mp_clan_screen_vtable;
    s->x23C = 8;
    s->x240 = 0x38000000;
    s->x24C = (u8 *)s + 0x394;
    slider_init(&slider, 44, 0, NULL, 0x3800002B, func_L00_00764E60(), 1.0f, 0x70B6AB9E);
    text_init(&title, s->x240 | 0x47, mp_clan_empty_label_l00);
    text_init(&a, s->x240 | 0x46, text_get(0xFC6));
    text_init(&b, s->x240 | 0x45, text_get(0xFC6));
    {
        s32 messages[6] = {
            s->x240 | 0x43, s->x240 | 0x42, s->x240 | 0x41,
            s->x240 | 0x40, s->x240 | 0x3F, s->x240 | 0x3E
        };
        s32 ids[6] = { 36, 35, 34, 33, 32, 31 };
        ItemPick pick;
        ItemText subtitle, c, d, e, f;
        Item first, second, third;
        ItemText g, h, i, j, k;
        Desc desc;
        Desc *dp;

        pick_init(&pick, messages, ids, 6, text_get(0x101B));
        text_init(&subtitle, s->x240 | 0x44, text_get(0x1654));
        label_init(&c, 9, s->x240 | 0x3D, text_get(0x1101), s->x240 | 0x39, NULL);
        label_init(&d, 8, s->x240 | 0x3C, text_get(0x1334), s->x240 | 0x38, NULL);
        label_init(&e, 7, s->x240 | 0x3B, text_get(0x1336), s->x240 | 0x37, NULL);
        label_init(&f, 6, s->x240 | 0x3A, text_get(0x3116), s->x240 | 0x36, NULL);
        button_init(&first, 19, s->x240 | 0x35, text_get(0x1171));
        button_init(&second, 15, s->x240 | 0x34, text_get(0x3118));
        button_init(&third, 11, s->x240 | 0x33, text_get(0x1395));
        text_init(&g, s->x240 | 0x32, text_get(0x3119));
        text_init(&h, s->x240 | 0x31, text_get(0x23C5));
        text_init(&i, s->x240 | 0x30, text_get(0x23BF));
        text_init(&j, s->x240 | 0x2F, text_get(0x124));
        text_init(&k, s->x240 | 0x2E, text_get(0xCD5));
        dp = &desc;
        item_init(&dp->b, 0xFFFFFFFF, 0, NULL);
        dp->x40 = -1;
        desc.count = 18;
        desc.items[0] = &slider.b;
        desc.items[1] = &title.b;
        desc.items[2] = &b.b;
        desc.items[3] = &pick.b;
        desc.items[4] = &a.b;
        desc.items[5] = &subtitle.b;
        desc.items[6] = &c.b;
        desc.items[7] = &d.b;
        desc.items[8] = &e.b;
        desc.items[9] = &f.b;
        desc.items[10] = &first;
        desc.items[11] = &second;
        desc.items[12] = &third;
        desc.items[13] = &g.b;
        desc.items[14] = &h.b;
        desc.items[15] = &i.b;
        desc.items[16] = &j.b;
        desc.items[17] = &k.b;
        mp_screen_create_widgets(s, dp);
    }
    return s;
}
