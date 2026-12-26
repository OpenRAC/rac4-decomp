#include "common.h"
#include "pal/menu_descriptor.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern u8 D_L00_004BEBB0[];
extern char mp_main_menu_blank_text[];
extern s32 *mp_game_settings_construct_ntsc(s32 *);
extern s32 func_L00_00764E60(void);

typedef struct {
    Item b;
    s32 msg, x44, x48, x4C, x50, x54, x58, x5C;
    u8 x60;
} ItemList;

static inline void list_init(ItemList *p, u32 id, s32 msg, const char *text, s32 msg2, s32 rows, s32 cols, s32 mode, s32 flags)
{
    item_init(&p->b, id, msg, text);
    p->b.type = 8;
    p->msg = msg2;
    p->x44 = rows;
    p->x48 = cols;
    p->x4C = mode;
    p->x50 = flags;
    p->x54 = -1;
    p->x5C = -1;
    p->x58 = -1;
    p->x60 = 0;
}

/* Builds a screen with a slider, seven buttons, a number, a group, a picker and several text
   items, then hands them to the menu builder. Returns the screen. */
Menu *mp_main_menu_construct(Menu *self)
{
    ItemSlider slider;
    ItemText title;
    Item b0, b1, b2, b3, b4, b5, b6;
    ItemList list;

    mp_screen_new(self);
    self->x58 = D_L00_004BEBB0;
    mp_game_settings_construct_ntsc((s32 *)((u8 *)self + 0x278));
    *((u8 *)self + 0x2AE8) = 0;
    self->x23C = 25;
    self->x240 = 0x4A000000;
    self->x24C = (u8 *)self + 0x2AEC;
    slider_init(&slider, 0x26, 0, NULL, self->x240 | 0x25, func_L00_00764E60(), 1.0f, 0x70B6AB9E);
    text_init(&title, self->x240 | 0x3F, mp_main_menu_blank_text);
    button_init(&b0, 0x20, self->x240 | 0x3E, text_get(0x10DA));
    button_init(&b1, 0x1F, self->x240 | 0x3D, text_get(0xF82));
    button_init(&b2, 0x1E, self->x240 | 0x3C, text_get(0xF65));
    button_init(&b3, 0x1D, self->x240 | 0x3B, text_get(0xF66));
    button_init(&b4, 0x1C, self->x240 | 0x3A, text_get(0xF67));
    button_init(&b5, 0x1B, self->x240 | 0x39, text_get(0xF68));
    button_init(&b6, 0x1A, self->x240 | 0x38, text_get(0x2421));
    list_init(&list, 0x18, self->x240 | 0x36, text_get(0x1005), self->x240 | 0x35, 1, 1, 2, 1);
    {
        s32 options[3] = { self->x240 | 0x34, self->x240 | 0x33, self->x240 | 0x32 };
        ItemGroup group;
        ItemText caption;

        group_init(&group, self->x240 | 0x13, 3, options);
        text_init(&caption, self->x240 | 0x31, text_get(0x117E));
        {
            s32 msgs[4] = { self->x240 | 0x30, self->x240 | 0x2F, self->x240 | 0x2E, self->x240 | 0x2D };
            s32 ids[4] = { 14, 13, 12, 11 };
            ItemPick pick;
            ItemText a, b, c, d;
            Desc desc;
            Desc *dp;

            pick_init(&pick, msgs, ids, 4, text_get(0x101A));
            text_init(&a, self->x240 | 0x2C, text_get(0xF5B));
            text_init(&b, self->x240 | 0x2A, text_get(0x23C6));
            text_init(&c, self->x240 | 0x2B, text_get(0x23C5));
            text_init(&d, self->x240 | 0x28, text_get(0x18D5));

            dp = &desc;
            item_init(&dp->b, 0xFFFFFFFF, 0, NULL);
            dp->x40 = -1;
            desc.count = 17;
            desc.items[0] = &slider.b;
            desc.items[1] = &title.b;
            desc.items[2] = &b0;
            desc.items[3] = &b1;
            desc.items[4] = &b2;
            desc.items[5] = &b3;
            desc.items[6] = &b4;
            desc.items[7] = &b5;
            desc.items[8] = &b6;
            desc.items[9] = &list.b;
            desc.items[10] = &group.b;
            desc.items[11] = &caption.b;
            desc.items[12] = &pick.b;
            desc.items[13] = &a.b;
            desc.items[14] = &c.b;
            desc.items[15] = &b.b;
            desc.items[16] = &d.b;
            mp_screen_create_widgets(self, dp);
        }
    }
    return self;
}
