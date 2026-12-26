#include "pal/menu_descriptor.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern u8 mp_button_prompt_screen_vtable_l00[];

/* Constructs a prompt screen with a title, a group selector and eight action buttons, and clears
   its auto-close flag. */
Menu *mp_button_prompt_screen_init(Menu *screen)
{
    ItemText title;

    mp_screen_new(screen);
    screen->x58 = mp_button_prompt_screen_vtable_l00;
    screen->x238 = 0xFFFFFFFF;
    screen->x23C = 0x1C;
    screen->x240 = 0x3D000000;
    screen->x24C = (u8 *)screen + 0x26C;
    text_init(&title, screen->x240 | 0xE, NULL);
    {
        s32 ids[4] = { screen->x240 | 12, screen->x240 | 11, screen->x240 | 10, screen->x240 | 9 };
        ItemGroup group;
        Item button0, button1, button2, button3, button4, button5, button6, button7;
        Desc d;
        Desc *dp;

        group_init(&group, screen->x240 | 3, 4, ids);
        button_init(&button0, 0xFFFFFFFF, 0, text_get(0x102B));
        button_init(&button1, 0xFFFFFFFF, 0, text_get(0x102C));
        button_init(&button2, 0xFFFFFFFF, 0, text_get(0x102D));
        button_init(&button3, 0xFFFFFFFF, 0, text_get(0x102E));
        button_init(&button4, 0xFFFFFFFF, 0, text_get(0x102F));
        button_init(&button5, 0xFFFFFFFF, 0, text_get(0xF5F));
        button_init(&button6, 0xFFFFFFFF, 0, text_get(0xFE3));
        button_init(&button7, 0xFFFFFFFF, 0, text_get(0x1030));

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
        mp_screen_create_widgets(screen, dp);
    }
    screen->x268 = 0;
    return screen;
}
