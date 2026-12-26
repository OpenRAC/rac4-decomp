#include "pal/menu_descriptor.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern u8 mp_challenges_screen_vtable_l00[];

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
Menu *mp_challenges_screen_new(Menu *screen)
{
    ItemText title;
    mp_screen_new(screen);
    screen->x58 = mp_challenges_screen_vtable_l00;
    screen->x238 = 0xFFFFFFFF;
    screen->x240 = 0x37000000;
    screen->x23C = 7;
    screen->x24C = (u8 *)screen + 0x1344;
    text_init(&title, screen->x240 | 0x45, text_get(0x1001));
    {
        s32 ids1[4] = { 0x26, 0x25, 0x24, 0x23 };
        s32 msgs1[4] = { screen->x240 | 0x43, screen->x240 | 0x42, screen->x240 | 0x41, screen->x240 | 0x40 };
        ItemPick first;
        ItemText label1;

        pick_init(&first, msgs1, ids1, 4, text_get(0x1021));
        text_init(&label1, screen->x240 | 0x44, text_get(0x1002));
        {
            s32 ids2[4] = { 0x15, 0x14, 0x13, 0x12 };
            s32 msgs2[4] = { screen->x240 | 0x3B, screen->x240 | 0x3A, screen->x240 | 0x39, screen->x240 | 0x38 };
            ItemPick second;
            ItemText label2;

            pick_init(&second, msgs2, ids2, 4, text_get(0x1022));
            text_init(&label2, screen->x240 | 0x37, text_get(0x1003));
            {
                s32 ids3[3] = { 0x10, 0xF, 0xE };
                s32 msgs3[3] = { screen->x240 | 0x36, screen->x240 | 0x35, screen->x240 | 0x34 };
                ItemPick third;
                ItemEdit edit;
                Item button;
                Desc d;
                Desc *dp;

                pick_init(&third, msgs3, ids3, 3, text_get(0x1023));
                edit_init(&edit, 0x20, screen->x240 | 0x3E, text_get(0xFCA), screen->x240 | 0x3D, 16);
                item_init(&button, 0x1F, screen->x240 | 0x3C, text_get(0xFDA));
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
                mp_screen_create_widgets(screen, dp);
            }
        }
    }
    return screen;
}
