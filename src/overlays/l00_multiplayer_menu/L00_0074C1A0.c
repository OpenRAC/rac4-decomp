#include "common.h"
#include "pal/menu_descriptor.h"
extern const char *func_0045E038(s32 id);
extern void func_L00_0071AFE8(Menu *, Desc *);

extern u8 D_L00_004BED90[];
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
Menu *func_L00_0074C1A0(Menu *s)
{
    ItemSlider slider;
    ItemText title, heading, name, value, caption;

    func_L00_0071AEF0(s);
    s->x58 = D_L00_004BED90;
    s->x238 = 0xFFFFFFFF;
    s->x240 = 0x55000000;
    s->x23C = 26;
    s->x24C = (u8 *)s + 0x754;
    slider_init(&slider, 0x48, 0, NULL, 0x55000047, func_L00_00764E60(), 1.0f, 0x70B6AB9E);
    text_init(&title, s->x240 | 0x75, "");
    text_init(&heading, s->x240 | 0x4F, func_0045E038(0x310C));
    text_init(&name, s->x240 | 0x74, func_0045E038(0x3108));
    text_init(&value, s->x240 | 0x5D, NULL);
    text_init(&caption, s->x240 | 0x73, func_0045E038(0x1005));
    {
        s32 messages1[10] = {
            s->x240 | 0x72, s->x240 | 0x71, s->x240 | 0x70, s->x240 | 0x6F,
            s->x240 | 0x6E, s->x240 | 0x6D, s->x240 | 0x6C, s->x240 | 0x6B,
            s->x240 | 0x6A, s->x240 | 0x69
        };
        ItemPick pick1;

        choice_init(&pick1, messages1, NULL, 10, NULL);
        {
            s32 messages2[10] = {
                s->x240 | 0x68, s->x240 | 0x67, s->x240 | 0x66, s->x240 | 0x65,
                s->x240 | 0x64, s->x240 | 0x63, s->x240 | 0x62, s->x240 | 0x61,
                s->x240 | 0x60, s->x240 | 0x5F
            };
            ItemPick pick2;

            choice_init(&pick2, messages2, NULL, 10, NULL);
            {
                s32 messages3[8] = {
                    s->x240 | 0x5E, s->x240 | 0x5C, s->x240 | 0x5B, s->x240 | 0x5A,
                    s->x240 | 0x59, s->x240 | 0x58, s->x240 | 0x57, s->x240 | 0x56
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
                label_init(&label, 0x1A, 0, NULL, s->x240 | 0x55, "");
                button_init(&empty, 0xFFFFFFFF, 0, NULL);
                button_init(&b0, 0x13, s->x240 | 0x54, func_0045E038(0x3109));
                button_init(&b1, 0xE, s->x240 | 0x53, func_0045E038(0xF83));
                button_init(&b2, 0x9, s->x240 | 0x51, func_0045E038(0xF82));
                button_init(&b3, 0x4, s->x240 | 0x50, func_0045E038(0x310A));
                button_init(&b4, 0xE, s->x240 | 0x53, "");
                button_init(&b5, 0x9, s->x240 | 0x51, "");
                button_init(&b6, 0x4, s->x240 | 0x50, "");
                button_init(&b7, 0x13, s->x240 | 0x54, func_0045E038(0x310B));
                slider_init(&icon0, 0xFFFFFFFF, 0, NULL, s->x240 | 0x46, 0x756F, 1.0f, 0x70B6AB9E);
                slider_init(&icon1, 0xFFFFFFFF, 0, NULL, s->x240 | 0x25, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon2, 0xFFFFFFFF, 0, NULL, s->x240 | 0x24, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon3, 0xFFFFFFFF, 0, NULL, s->x240 | 0x23, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon4, 0xFFFFFFFF, 0, NULL, s->x240 | 0x22, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon5, 0xFFFFFFFF, 0, NULL, s->x240 | 0x21, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon6, 0xFFFFFFFF, 0, NULL, s->x240 | 0x20, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon7, 0xFFFFFFFF, 0, NULL, s->x240 | 0x1F, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon8, 0xFFFFFFFF, 0, NULL, s->x240 | 0x1E, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon9, 0xFFFFFFFF, 0, NULL, s->x240 | 0x2E, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon10, 0xFFFFFFFF, 0, NULL, s->x240 | 0x2D, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon11, 0xFFFFFFFF, 0, NULL, s->x240 | 0x2C, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon12, 0xFFFFFFFF, 0, NULL, s->x240 | 0x2B, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon13, 0xFFFFFFFF, 0, NULL, s->x240 | 0x2A, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon14, 0xFFFFFFFF, 0, NULL, s->x240 | 0x28, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon15, 0xFFFFFFFF, 0, NULL, s->x240 | 0x27, 0x756E, 1.0f, 0x70B6AB9E);
                slider_init(&icon16, 0xFFFFFFFF, 0, NULL, s->x240 | 0x26, 0x756E, 1.0f, 0x70B6AB9E);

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
                func_L00_0071AFE8(s, dp);
            }
        }
    }
    return s;
}
