#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Item {
    s32 type;
    u32 id;
    s32 msg;
    char text[0x34];
} Item;

typedef struct ItemText {
    Item b;
    s32 msg2;
    char text2[0xC8];
} ItemText;

typedef struct MenuLayoutDesc {
    Item b;
    s32 x40;
    s32 item_count;
    Item *items[96];
} MenuLayoutDesc;

typedef struct ItemEdit {
    Item b;
    s32 msg2;
    char text2[0xC8];
    s32 max_length;
    u8 flags[3];
} ItemEdit;

typedef struct OptionListItem {
    Item b;
    s32 msg2;
    s32 count;
    const char **opts;
    s32 x4C;
} OptionListItem;

typedef struct SliderItem {
    Item b;
    s32 msg2;
    s32 x44;
    s32 x48;
    f32 x4C;
    s32 x50;
    f32 x54;
    s32 x58;
    u8 pad5C[4];
} SliderItem;

typedef struct NumberItem {
    Item b;
    s32 msg2;
    s32 value;
    s32 low;
    s32 high;
    s32 step;
    s32 text54;
    s32 x58;
    s32 x5C;
    u8 x60;
} NumberItem;

typedef struct TableItem {
    Item b;
    s32 count;
    s32 *ids;
    s32 *names;
    s32 *values;
    s32 x50;
    s32 x54;
    s32 x58;
    s32 x5C;
} TableItem;

typedef struct CreateGameMenuInit {
    u8 pad0[0x58];
    void *vtable;
    u8 pad5C[0x238 - 0x5C];
    u32 x238;
    s32 x23C;
    s32 gui_id_base;
    u8 pad244[0x24C - 0x244];
    void *x24C;
    u8 pad250[0x2A0 - 0x250];
    u8 x2A0;
    u8 pad2A1[3];
    u8 settings_block[0x708 - 0x2A4];
    s32 x708;
    u8 pad70C[0x734 - 0x70C];
    u8 x734[0x14];
    u8 x748[4];
    u8 x74C;
    u8 pad74D[3];
    u8 x750[4];
} CreateGameMenuInit;

extern void *mp_screen_new(void *);
extern void mp_widget_desc_set(void *, u32, s32, char *);
extern void mp_text_row_desc_set(void *, u32, s32, s32, s32, s32);
extern void mp_screen_create_widgets(CreateGameMenuInit *, MenuLayoutDesc *);
extern s32 mp_game_settings_construct(void *);
extern s32 mp_map_count(void);
extern s32 *mp_map_names_get(void);
extern s32 mp_game_type_count(void);
extern s32 *mp_game_type_names_get(void);
extern s32 mp_eight_toggle_screen_option_count(void);
extern s32 mp_eight_toggle_screen_flag_index(s32);
extern s32 func_L00_00764E60(void);
extern const char *text_get(s32 id);
extern void libc_memset(void *, s32, s32);
extern void net_settings_restore(void);
extern u8 create_game_menu_vtable[];

/* The id of one row of the menu's table. */
static inline s32 entry_id(CreateGameMenuInit *self, s32 row)
{
    return self->gui_id_base | row;
}

static inline void item_init(Item *it, u32 id, s32 msg, const char *text)
{
    it->type = -1;
    mp_widget_desc_set(it, id, msg, (char *)text);
}

static inline void text_init(ItemText *p, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set(&p->b, 0xFFFFFFFF, 0, 0, msg2, (s32)text2);
}

static inline void slider_init(SliderItem *p, u32 id, s32 msg, const char *text, s32 msg2, s32 x44, f32 scale, s32 x58)
{
    item_init(&p->b, id, msg, text);
    p->b.type = 3;
    p->msg2 = msg2;
    p->x44 = x44;
    p->x48 = 0;
    p->x50 = 0;
    p->x4C = scale;
    p->x54 = scale;
    p->x58 = x58;
}

static inline void button_init(Item *p, u32 id, s32 msg, const char *text)
{
    item_init(p, id, msg, text);
    p->type = 0;
}

static inline void edit_init(ItemEdit *p, u32 id, s32 msg, const char *text, s32 msg2, s32 length)
{
    item_init(&p->b, id, msg, text);
    p->msg2 = msg2;
    p->b.type = 11;
    p->text2[0] = 0;
    p->flags[0] = 0;
    p->max_length = length;
    p->flags[1] = 0;
    p->flags[2] = 0;
}

static inline void edit_flags(ItemEdit *p, s32 f0, s32 f1, s32 f2)
{
    p->flags[1] = f1;
    p->flags[2] = f2;
}

static inline void list_init(OptionListItem *p, u32 id, s32 msg, const char *text, s32 msg2, s32 count, const char **opts, s32 x4C)
{
    item_init(&p->b, id, msg, text);
    p->msg2 = msg2;
    p->b.type = 2;
    p->count = count;
    p->opts = opts;
    p->x4C = x4C;
}

/* A number with its range, its step, the text shown for its lowest value and the flag at 0x60, which is 0 for every number of this screen. */
static inline void number_init(NumberItem *p, u32 id, s32 msg, const char *text, s32 msg2, s32 value, s32 low, s32 high, s32 step, s32 text54, s32 x60)
{
    item_init(&p->b, id, msg, text);
    p->b.type = 8;
    p->msg2 = msg2;
    p->value = value;
    p->low = low;
    p->high = high;
    p->step = step;
    p->text54 = text54;
    p->x5C = -1;
    p->x58 = -1;
    p->x60 = x60;
}

static inline void table_init(TableItem *p, s32 count, s32 *names, s32 *ids, s32 *values)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->b.type = 5;
    p->count = count;
    p->ids = ids;
    p->names = names;
    p->values = values;
    p->x50 = 0;
    p->x54 = 0;
    p->x58 = 0;
    p->x5C = 0;
}

static inline void desc_init(MenuLayoutDesc *p)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->x40 = -1;
}

/* Build the game options screen: name, map and mode, the rule lists and
   numbers, a ten-row table and the buttons, forty-two items in all. */
CreateGameMenuInit *create_game_menu_construct(CreateGameMenuInit *menu)
{
    SliderItem header_slider;
    ItemText title;
    ItemEdit game_name;
    OptionListItem mode_list;
    OptionListItem map_list;

    mp_screen_new(menu);
    menu->vtable = create_game_menu_vtable;
    mp_game_settings_construct(menu->settings_block);
    menu->x238 = 0xFFFFFFFF;
    menu->x23C = 0xB;
    menu->gui_id_base = 0x3E000000;
    menu->x24C = menu->x750;

    slider_init(&header_slider, 0x2C, 0, 0, 0x3E00002B, func_L00_00764E60(), 1.0f, 0x70B6AB9E);
    text_init(&title, entry_id(menu, 0x49), NULL);
    edit_init(&game_name, 0x25, 0, text_get(0xFE6), 0, 0x10);
    edit_flags(&game_name, 0, 1, 0);
    list_init(&mode_list, 0xFFFFFFFF, 0, text_get(0x2EA3), 0, mp_game_type_count(), (const char **)mp_game_type_names_get(), 0);
    list_init(&map_list, 0xFFFFFFFF, 0, text_get(0xFE9), 0, mp_map_count(), (const char **)mp_map_names_get(), 0);
    {
        const char *names1[2] = { text_get(0x102C), text_get(0x102B) };
        OptionListItem list2;
        NumberItem number0;

        list_init(&list2, 0xFFFFFFFF, 0, text_get(0xF5D), 0, 2, names1, 0);
        number_init(&number0, 0xFFFFFFFF, 0, text_get(0x3516), 0, 0, 0, 30, 5, 0x1328, 0);
    {
        const char *names2[3] = { text_get(0xF3F), text_get(0xF3E), text_get(0x34B8) };
        OptionListItem list3;

        list_init(&list3, 0xFFFFFFFF, 0, text_get(0x351A), 0, 3, names2, 1);
    {
        const char *names3[2] = { text_get(0xF3F), text_get(0xF3E) };
        OptionListItem list4;

        list_init(&list4, 0xFFFFFFFF, 0, text_get(0xF41), 0, 2, names3, 1);
    {
        const char *names4[3] = { text_get(0xF3F), text_get(0xF3E), text_get(0x311A) };
        OptionListItem list5;

        list_init(&list5, 0xFFFFFFFF, 0, text_get(0x2EC5), 0, 3, names4, 1);
    {
        const char *names5[3] = { text_get(0xF2C), text_get(0x3487), text_get(0x3488) };
        OptionListItem list6;
        OptionListItem list7;
        OptionListItem list8;
        NumberItem number1;
        NumberItem number2;
        NumberItem number3;
        NumberItem number4;

        list_init(&list6, 0xFFFFFFFF, 0, text_get(0x3486), 0, 3, names5, 0);
        list_init(&list7, 0xFFFFFFFF, 0, text_get(0x341F), 0, 2, names3, 0);
        list_init(&list8, 0xFFFFFFFF, 0, text_get(0x3420), 0, 2, names3, 0);
        number_init(&number1, 0xFFFFFFFF, 0, text_get(0x3421), 0, 15, 5, 15, 5, -1, 0);
        number_init(&number2, 0xFFFFFFFF, 0, text_get(0x2EE2), 0, 70, 10, 500, 10, -1, 0);
        number_init(&number3, 0xFFFFFFFF, 0, text_get(0x2EA4), 0, 30, 0, 120, 15, -1, 0);
        number_init(&number4, 0xFFFFFFFF, 0, text_get(0x2EA5), 0, 5, 0, 10, 1, -1, 0);
    {
        const char *names6[2] = { text_get(0x311B), text_get(0x311C) };
        OptionListItem list9;

        list_init(&list9, 0xFFFFFFFF, 0, text_get(0x311D), 0, 2, names6, 0);
    {
        const char *names7[3] = { text_get(0x1328), text_get(0x311E), text_get(0x311F) };
        OptionListItem list10;
        NumberItem number5;
        OptionListItem list11;
        OptionListItem list12;
        NumberItem number6;
        OptionListItem list13;
        OptionListItem list14;
        OptionListItem list15;
        NumberItem number7;
        NumberItem number8;
        OptionListItem list16;
        OptionListItem list17;
        NumberItem number9;
        NumberItem number10;

        list_init(&list10, 0xFFFFFFFF, 0, text_get(0x3120), 0, 3, names7, 0);
        number_init(&number5, 0xFFFFFFFF, 0, text_get(0x2EC4), 0, 10, 0, 50, 5, 0x1328, 0);
        list_init(&list11, 0xFFFFFFFF, 0, text_get(0x3512), 0, 2, names3, 0);
        list_init(&list12, 0xFFFFFFFF, 0, text_get(0x2EC6), 0, 2, names3, 0);
        number_init(&number6, 0xFFFFFFFF, 0, text_get(0x2EC1), 0, 3, 0, 10, 1, 0x1328, 0);
        list_init(&list13, 0xFFFFFFFF, 0, text_get(0x2EC2), 0, 2, names3, 0);
        list_init(&list14, 0xFFFFFFFF, 0, text_get(0x2EC3), 0, 2, names3, 1);
        list_init(&list15, 0xFFFFFFFF, 0, text_get(0x3121), 0, 2, names3, 1);
        number_init(&number7, 0xFFFFFFFF, 0, text_get(0x2EC9), 0, 60, 0, 300, 30, 0x1328, 0);
        number_init(&number8, 0xFFFFFFFF, 0, text_get(0x2ECA), 0, 0, 0, 180, 30, -1, 0);
        list_init(&list16, 0xFFFFFFFF, 0, text_get(0x2EC6), 0, 2, names3, 0);
        list_init(&list17, 0xFFFFFFFF, 0, text_get(0x3122), 0, 2, names3, 0);
        number_init(&number9, 0xFFFFFFFF, 0, text_get(0x3123), 0, 0, 0, 75, 25, -1, 0);
        number_init(&number10, 0xFFFFFFFF, 0, text_get(0x2EC4), 0, 10, 0, 30, 5, 0x1328, 0);
    {
        const char *names8[3] = { text_get(0x3487), text_get(0x3517), text_get(0x3518) };
        OptionListItem list18;

        list_init(&list18, 0xFFFFFFFF, 0, text_get(0x2ECB), 0, 3, names8, 0);
    {
        const char *names9[4] = { text_get(0xF3F), text_get(0x3513), text_get(0xF2C), text_get(0x3514) };
        OptionListItem list19;

        list_init(&list19, 0xFFFFFFFF, 0, text_get(0x3519), 0, 4, names9, 2);
    {
        s32 table_ids[10] = { 0x25, 0x24, 0x23, 0x22, 0x21, 0x20, 0x1F, 0x1E, 0x1D, 0x1C };
        s32 table_rows[10] = { entry_id(menu, 0x48), entry_id(menu, 0x47), entry_id(menu, 0x46), entry_id(menu, 0x45), entry_id(menu, 0x44), entry_id(menu, 0x43), entry_id(menu, 0x42), entry_id(menu, 0x41), entry_id(menu, 0x40), entry_id(menu, 0x3F) };
        s32 table_values[10] = { entry_id(menu, 0x3E), entry_id(menu, 0x3D), entry_id(menu, 0x3C), entry_id(menu, 0x3B), entry_id(menu, 0x3A), entry_id(menu, 0x39), entry_id(menu, 0x38), entry_id(menu, 0x37), entry_id(menu, 0x36), entry_id(menu, 0x35) };
        TableItem table;
        Item button0;
        Item button1;
        Item button2;
        ItemText text0;
        ItemText text1;
        ItemText text2;
        ItemText text3;
        MenuLayoutDesc layout;

        table_init(&table, 10, table_rows, table_ids, table_values);
        button_init(&button0, 0x10, entry_id(menu, 0x34), text_get(0x2EA7));
        button_init(&button1, 0xB, entry_id(menu, 0x33), text_get(0xF41));
        button_init(&button2, 6, entry_id(menu, 0x32), text_get(0x23F2));
        text_init(&text0, entry_id(menu, 0x31), text_get(0xFE5));
        text_init(&text1, entry_id(menu, 0x30), text_get(0x132B));
        text_init(&text2, entry_id(menu, 0x2F), text_get(0x124));
        text_init(&text3, entry_id(menu, 0x2E), text_get(0xCD5));

        desc_init(&layout);
        layout.item_count = 42;
        layout.items[0] = &header_slider.b;
        layout.items[1] = &title.b;
        layout.items[2] = &game_name.b;
        layout.items[3] = &mode_list.b;
        layout.items[4] = &map_list.b;
        layout.items[5] = &list2.b;
        layout.items[6] = &number0.b;
        layout.items[7] = &list3.b;
        layout.items[8] = &list4.b;
        layout.items[9] = &list5.b;
        layout.items[10] = &list6.b;
        layout.items[11] = &list7.b;
        layout.items[12] = &list8.b;
        layout.items[13] = &number1.b;
        layout.items[14] = &number2.b;
        layout.items[15] = &number3.b;
        layout.items[16] = &number4.b;
        layout.items[17] = &list9.b;
        layout.items[18] = &list10.b;
        layout.items[19] = &number5.b;
        layout.items[20] = &list11.b;
        layout.items[21] = &list12.b;
        layout.items[22] = &number6.b;
        layout.items[23] = &list13.b;
        layout.items[24] = &list14.b;
        layout.items[25] = &list15.b;
        layout.items[26] = &number7.b;
        layout.items[27] = &number8.b;
        layout.items[28] = &list16.b;
        layout.items[29] = &list17.b;
        layout.items[30] = &number9.b;
        layout.items[31] = &number10.b;
        layout.items[32] = &list18.b;
        layout.items[33] = &list19.b;
        layout.items[34] = &table.b;
        layout.items[35] = &button0;
        layout.items[36] = &button1;
        layout.items[37] = &button2;
        layout.items[38] = &text0.b;
        layout.items[39] = &text1.b;
        layout.items[40] = &text2.b;
        layout.items[41] = &text3.b;
        net_settings_restore();
        menu->x2A0 = 0;
        menu->x708 = 0;
        mp_screen_create_widgets(menu, &layout);
        menu->x74C = 1;
        libc_memset(menu->x734, 0, sizeof(menu->x734));
        {
        s32 i;
        s32 j;

        for (i = 0; i < mp_eight_toggle_screen_option_count(); i++) {
            menu->x734[mp_eight_toggle_screen_flag_index(i)] = 1;
        }
        for (j = 0; j < 4; j++) {
            menu->x748[j] = 1;
        }
        }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
    return menu;
}
