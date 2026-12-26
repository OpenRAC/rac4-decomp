#include "common.h"
#include "pal/menu_descriptor.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
extern const char *text_get(s32 id);
extern void mp_screen_create_widgets(Menu *, Desc *);

extern u8 mp_staging_vtable_l00[];
extern s32 func_L00_00764E60(void);

static inline void choice_init(ItemPick *p, s32 *msgs, s32 *ids, s32 count, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->b.type = 7;
    p->msgs = msgs;
    p->ids = ids;
    p->count = count;
    p->x4C = 0;
    p->x50 = 0;
    p->text2 = text2;
    p->x58 = 0;
    p->x5C = 0;
    p->x60 = 2;
    p->x64 = 0;
}

/* Construct three selectors and the corresponding labels, buttons and slider icons. */
Menu *mp_staging_construct(Menu *screen)
{
    ItemSlider slider;
    ItemText title, heading, name, value, caption;

    mp_screen_new(screen);
    screen->x58 = mp_staging_vtable_l00;
    screen->x238 = 0xFFFFFFFF;
    screen->x240 = 0x55000000;
    screen->x23C = 26;
    screen->x24C = (u8 *)screen + 0x754;
    slider_init(&slider, 0x48, 0, NULL, 0x55000047, func_L00_00764E60(), 1.0f, 0x70B6AB9E);
    text_init(&title, screen->x240 | 0x75, "");
    text_init(&heading, screen->x240 | 0x4F, text_get(0x310C));
    text_init(&name, screen->x240 | 0x74, text_get(0x3108));
    text_init(&value, screen->x240 | 0x5D, NULL);
    text_init(&caption, screen->x240 | 0x73, text_get(0x1005));
    {
        s32 messages1[10] = {
            screen->x240 | 0x72, screen->x240 | 0x71, screen->x240 | 0x70, screen->x240 | 0x6F,
            screen->x240 | 0x6E, screen->x240 | 0x6D, screen->x240 | 0x6C, screen->x240 | 0x6B,
            screen->x240 | 0x6A, screen->x240 | 0x69
        };
        ItemPick pick1;

        choice_init(&pick1, messages1, NULL, 10, NULL);
        {
            s32 messages2[10] = {
                screen->x240 | 0x68, screen->x240 | 0x67, screen->x240 | 0x66, screen->x240 | 0x65,
                screen->x240 | 0x64, screen->x240 | 0x63, screen->x240 | 0x62, screen->x240 | 0x61,
                screen->x240 | 0x60, screen->x240 | 0x5F
            };
            ItemPick pick2;

            choice_init(&pick2, messages2, NULL, 10, NULL);
            {
                s32 messages3[8] = {
                    screen->x240 | 0x5E, screen->x240 | 0x5C, screen->x240 | 0x5B, screen->x240 | 0x5A,
                    screen->x240 | 0x59, screen->x240 | 0x58, screen->x240 | 0x57, screen->x240 | 0x56
                };
                s32 ids[8] = {56, 55, 54, 53, 52, 51, 50, 49};
                ItemPick pick3;
                ItemText label;
                Item empty, b0, b1, b2, b3, b4, b5, b6, b7;
                ItemSlider icon0, icon1, icon2, icon3, icon4, icon5;
                ItemSlider icon6, icon7, icon8, icon9, icon10, icon11;
                ItemSlider icon12, icon13, icon14, icon15, icon16;
                Desc desc;
                Desc *dp;

                choice_init(&pick3, messages3, ids, 8, NULL);
                label_init(&label, 0x1A, 0, NULL, screen->x240 | 0x55, "");
                button_init(&empty, 0xFFFFFFFF, 0, NULL);
                button_init(&b0, 0x13, screen->x240 | 0x54, text_get(0x3109));
                button_init(&b1, 0xE, screen->x240 | 0x53, text_get(0xF83));
                button_init(&b2, 0x9, screen->x240 | 0x51, text_get(0xF82));
                button_init(&b3, 0x4, screen->x240 | 0x50, text_get(0x310A));
                button_init(&b4, 0xE, screen->x240 | 0x53, "");
                button_init(&b5, 0x9, screen->x240 | 0x51, "");
                button_init(&b6, 0x4, screen->x240 | 0x50, "");
                button_init(&b7, 0x13, screen->x240 | 0x54, text_get(0x310B));
                slider_init(&icon0, 0xFFFFFFFF, 0, NULL, screen->x240 | 0x46, 0x756F, 1.0f, 0x70B6AB9E);
                slider_init(&icon1, 0xFFFFFFFF, 0, NULL, screen->x240 | 0x25, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon2, 0xFFFFFFFF, 0, NULL, screen->x240 | 0x24, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon3, 0xFFFFFFFF, 0, NULL, screen->x240 | 0x23, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon4, 0xFFFFFFFF, 0, NULL, screen->x240 | 0x22, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon5, 0xFFFFFFFF, 0, NULL, screen->x240 | 0x21, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon6, 0xFFFFFFFF, 0, NULL, screen->x240 | 0x20, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon7, 0xFFFFFFFF, 0, NULL, screen->x240 | 0x1F, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon8, 0xFFFFFFFF, 0, NULL, screen->x240 | 0x1E, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon9, 0xFFFFFFFF, 0, NULL, screen->x240 | 0x2E, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon10, 0xFFFFFFFF, 0, NULL, screen->x240 | 0x2D, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon11, 0xFFFFFFFF, 0, NULL, screen->x240 | 0x2C, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon12, 0xFFFFFFFF, 0, NULL, screen->x240 | 0x2B, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon13, 0xFFFFFFFF, 0, NULL, screen->x240 | 0x2A, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon14, 0xFFFFFFFF, 0, NULL, screen->x240 | 0x28, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon15, 0xFFFFFFFF, 0, NULL, screen->x240 | 0x27, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon16, 0xFFFFFFFF, 0, NULL, screen->x240 | 0x26, 0x756E, 1.0f, 0x70B6AB9E);

                dp = &desc;
                item_init(&dp->b, 0xFFFFFFFF, 0, NULL);
                dp->x40 = -1;
                desc.count = 36;
                desc.items[0] = &slider.b;
                desc.items[1] = &title.b;
                desc.items[2] = &heading.b;
                desc.items[3] = &name.b;
                desc.items[4] = &caption.b;
                desc.items[5] = &value.b;
                desc.items[6] = &pick1.b;
                desc.items[7] = &pick2.b;
                desc.items[8] = &pick3.b;
                desc.items[9] = &label.b;
                desc.items[10] = &empty;
                desc.items[11] = &b0;
                desc.items[12] = &b1;
                desc.items[13] = &b2;
                desc.items[14] = &b3;
                desc.items[15] = &b7;
                desc.items[16] = &b4;
                desc.items[17] = &b5;
                desc.items[18] = &b6;
                desc.items[19] = &icon0.b;
                desc.items[20] = &icon1.b;
                desc.items[21] = &icon2.b;
                desc.items[22] = &icon3.b;
                desc.items[23] = &icon4.b;
                desc.items[24] = &icon5.b;
                desc.items[25] = &icon6.b;
                desc.items[26] = &icon7.b;
                desc.items[27] = &icon8.b;
                desc.items[28] = &icon9.b;
                desc.items[29] = &icon10.b;
                desc.items[30] = &icon11.b;
                desc.items[31] = &icon12.b;
                desc.items[32] = &icon13.b;
                desc.items[33] = &icon14.b;
                desc.items[34] = &icon15.b;
                desc.items[35] = &icon16.b;
                mp_screen_create_widgets(screen, dp);
            }
        }
    }
    return screen;
}
