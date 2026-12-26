#include "common.h"
#include "pal/menu_descriptor.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
extern const char *text_get(s32 id);
extern void mp_screen_create_widgets(Menu *, Desc *);

extern u8 mp_lobby_menu_vtable_l00[];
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

static inline void icon_init(ItemSlider *p, u32 id, s32 msg, const char *text, s32 msg2, s32 x44, s32 x48, f32 x4C, s32 x50, f32 x54, s32 x58)
{
    item_init(&p->b, id, msg, text);
    p->b.type = 3;
    p->msg2 = msg2;
    p->x44 = x44;
    p->x48 = x48;
    p->x50 = x50;
    p->x4C = x4C;
    p->x54 = x54;
    p->x58 = x58;
}

typedef struct LobbyMenu {
    Menu b;
    u8 pad26C[0x30];
    s32 x29C;
} LobbyMenu;

/* The id of one of the page's own entries. */
static inline s32 entry_id(Menu *s, s32 index)
{
    return s->x240 | index;
}

/* Constructor of the lobby page: a slider, captions, two selectors, ten player rows with a
   button and three icons each, and the button prompts. Returns the page. */
Menu *mp_lobby_menu_construct(Menu *page)
{
    ItemSlider slider;
    ItemText line0, line1, line2, line3;
    ItemSlider icon;
    ItemText line4, line5;

    mp_screen_new(page);
    page->x58 = mp_lobby_menu_vtable_l00;
    ((LobbyMenu *)page)->x29C = 0;
    page->x238 = 0xFFFFFFFF;
    page->x240 = 0x52000000;
    page->x23C = 35;
    page->x24C = (u8 *)page + 0x4BC;
    icon_init(&slider, 0x21, 0, NULL, 0x52000020, func_L00_00764E60(), 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
    text_init(&line0, entry_id(page, 0x7E), NULL);
    text_init(&line1, entry_id(page, 0x7D), NULL);
    text_init(&line2, entry_id(page, 0x7C), NULL);
    text_init(&line3, entry_id(page, 0x7A), NULL);
    icon_init(&icon, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x79), 0x756F, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
    text_init(&line4, entry_id(page, 0x78), NULL);
    text_init(&line5, entry_id(page, 0x77), NULL);
    {
        s32 messages1[12] = {
            entry_id(page, 0x76), entry_id(page, 0x75), entry_id(page, 0x74), entry_id(page, 0x73),
            entry_id(page, 0x72), entry_id(page, 0x71), entry_id(page, 0x70), entry_id(page, 0x6F),
            entry_id(page, 0x6E), entry_id(page, 0x6D), entry_id(page, 0x6C), entry_id(page, 0x6B)
        };
        ItemPick pick1;

        choice_init(&pick1, messages1, NULL, 12, NULL);
        {
            s32 messages2[12] = {
                entry_id(page, 0x6A), entry_id(page, 0x69), entry_id(page, 0x68), entry_id(page, 0x67),
                entry_id(page, 0x66), entry_id(page, 0x65), entry_id(page, 0x64), entry_id(page, 0x63),
                entry_id(page, 0x62), entry_id(page, 0x61), entry_id(page, 0x60), entry_id(page, 0x5F)
            };
            ItemPick pick2;
            Item row0;
            ItemSlider left0, middle0, right0;
            Item row1;
            ItemSlider left1, middle1, right1;
            Item row2;
            ItemSlider left2, middle2, right2;
            Item row3;
            ItemSlider left3, middle3, right3;
            Item row4;
            ItemSlider left4, middle4, right4;
            Item row5;
            ItemSlider left5, middle5, right5;
            Item row6;
            ItemSlider left6, middle6, right6;
            Item row7;
            ItemSlider left7, middle7, right7;
            Item row8;
            ItemSlider left8, middle8, right8;
            Item row9;
            ItemSlider left9, middle9, right9;
            ItemText label;
            Item empty, text0, text1, text2, text3, text4;
            Desc desc;
            Desc *dp;

            choice_init(&pick2, messages2, NULL, 12, NULL);
            button_init(&row0, 0xF, entry_id(page, 0x49), "");
            icon_init(&left0, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x54), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&middle0, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x5E), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&right0, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x3F), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            button_init(&row1, 0xE, entry_id(page, 0x48), "");
            icon_init(&left1, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x53), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&middle1, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x5D), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&right1, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x3E), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            button_init(&row2, 0xD, entry_id(page, 0x47), "");
            icon_init(&left2, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x51), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&middle2, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x5C), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&right2, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x3D), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            button_init(&row3, 0xC, entry_id(page, 0x46), "");
            icon_init(&left3, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x50), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&middle3, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x5B), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&right3, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x3C), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            button_init(&row4, 0xB, entry_id(page, 0x45), "");
            icon_init(&left4, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x4F), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&middle4, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x5A), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&right4, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x3B), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            button_init(&row5, 0xA, entry_id(page, 0x44), "");
            icon_init(&left5, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x4E), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&middle5, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x59), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&right5, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x3A), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            button_init(&row6, 0x9, entry_id(page, 0x43), "");
            icon_init(&left6, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x4D), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&middle6, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x58), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&right6, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x39), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            button_init(&row7, 0x8, entry_id(page, 0x42), "");
            icon_init(&left7, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x4C), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&middle7, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x57), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&right7, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x38), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            button_init(&row8, 0x7, entry_id(page, 0x41), "");
            icon_init(&left8, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x4B), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&middle8, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x56), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&right8, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x37), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            button_init(&row9, 0x6, entry_id(page, 0x40), "");
            icon_init(&left9, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x4A), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&middle9, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x55), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            icon_init(&right9, 0xFFFFFFFF, 0, NULL, entry_id(page, 0x36), 0x756E, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
            label_init(&label, 4, 0, NULL, entry_id(page, 0x34), "");
            button_init(&empty, 0xFFFFFFFF, 0, NULL);
            button_init(&text0, 0xFFFFFFFF, entry_id(page, 0x33), text_get(0x362C));
            button_init(&text1, 0xFFFFFFFF, entry_id(page, 0x32), text_get(0x3435));
            button_init(&text2, 0xFFFFFFFF, entry_id(page, 0x31), text_get(0x23C6));
            button_init(&text3, 0xFFFFFFFF, entry_id(page, 0x30), text_get(0x2EAA));
            button_init(&text4, 0xFFFFFFFF, entry_id(page, 0x2F), text_get(0x23C1));

            dp = &desc;
            item_init(&dp->b, 0xFFFFFFFF, 0, NULL);
            dp->x40 = -1;
            desc.count = 57;
            desc.items[0] = &slider.b;
            desc.items[1] = &line0.b;
            desc.items[2] = &line1.b;
            desc.items[3] = &line2.b;
            desc.items[4] = &line3.b;
            desc.items[5] = &icon.b;
            desc.items[6] = &line4.b;
            desc.items[7] = &line5.b;
            desc.items[8] = &pick1.b;
            desc.items[9] = &pick2.b;
            desc.items[20] = &middle0.b;
            desc.items[30] = &left0.b;
            desc.items[10] = &row0;
            desc.items[40] = &right0.b;
            desc.items[21] = &middle1.b;
            desc.items[31] = &left1.b;
            desc.items[11] = &row1;
            desc.items[41] = &right1.b;
            desc.items[22] = &middle2.b;
            desc.items[32] = &left2.b;
            desc.items[12] = &row2;
            desc.items[42] = &right2.b;
            desc.items[23] = &middle3.b;
            desc.items[33] = &left3.b;
            desc.items[13] = &row3;
            desc.items[43] = &right3.b;
            desc.items[24] = &middle4.b;
            desc.items[34] = &left4.b;
            desc.items[14] = &row4;
            desc.items[44] = &right4.b;
            desc.items[25] = &middle5.b;
            desc.items[35] = &left5.b;
            desc.items[15] = &row5;
            desc.items[45] = &right5.b;
            desc.items[26] = &middle6.b;
            desc.items[36] = &left6.b;
            desc.items[16] = &row6;
            desc.items[46] = &right6.b;
            desc.items[27] = &middle7.b;
            desc.items[37] = &left7.b;
            desc.items[17] = &row7;
            desc.items[47] = &right7.b;
            desc.items[28] = &middle8.b;
            desc.items[38] = &left8.b;
            desc.items[18] = &row8;
            desc.items[48] = &right8.b;
            desc.items[29] = &middle9.b;
            desc.items[39] = &left9.b;
            desc.items[19] = &row9;
            desc.items[49] = &right9.b;
            desc.items[50] = &label.b;
            desc.items[51] = &empty;
            desc.items[52] = &text0;
            desc.items[53] = &text1;
            desc.items[54] = &text2;
            desc.items[55] = &text3;
            desc.items[56] = &text4;
            mp_screen_create_widgets(page, dp);
        }
    }
    return page;
}
