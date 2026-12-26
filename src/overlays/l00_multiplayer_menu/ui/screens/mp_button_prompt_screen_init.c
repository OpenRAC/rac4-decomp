/* cflags: -O2 -G8 */
#include "common.h"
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

typedef struct Desc {
    Item b;
    s32 x40;
    s32 count;
    Item *items[96];
} Desc;

typedef struct ButtonPromptScreen {
    u8 pad0[0x58];
    void *vtable;
    u8 pad5C[0x238 - 0x5C];
    u32 x238;
    s32 x23C;
    s32 gui_id_base;
    u8 pad244[0x24C - 0x244];
    void *x24C;
    u8 pad250[0x18];
    u8 auto_close;
} ButtonPromptScreen;

extern void *mp_screen_new(void *);
extern void mp_widget_desc_set(void *, u32, s32, char *);
extern void mp_text_row_desc_set(void *, u32, s32, s32, s32, s32);
extern void mp_screen_create_widgets(ButtonPromptScreen *, Desc *);
extern const char *text_get(s32 id);

static inline void item_init(Item *it, u32 id, s32 msg, const char *text)
{
    it->type = -1;
    mp_widget_desc_set(it, id, msg, (char *)text);
}

static inline void label_init(ItemText *p, u32 id, s32 msg, const char *text, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set(&p->b, id, msg, (s32)text, msg2, (s32)text2);
}

static inline void text_init(ItemText *p, s32 msg2, const char *text2)
{
    label_init(p, 0xFFFFFFFF, 0, 0, msg2, text2);
}

typedef struct ItemSlider {
    Item b;
    s32 msg2;
    s32 x44;
    s32 x48;
    f32 x4C;
    s32 x50;
    f32 x54;
    s32 x58;
    u8 pad5C[4];
} ItemSlider;

static inline void slider_init(ItemSlider *p, u32 id, s32 msg, const char *text, s32 msg2, s32 x44, f32 scale, s32 x58)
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

typedef struct {
    Item b;
    s32 msg;
    s32 count;
    s32 *ids;
    s32 x4C, x50;
} ItemGroup;

static inline void group_init(ItemGroup *p, s32 msg, s32 count, s32 *ids)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->b.type = 12;
    p->msg = msg;
    p->count = count;
    p->ids = ids;
    p->x4C = 0;
    p->x50 = 0;
}

typedef struct ItemPick {
    Item b;
    s32 *msgs;
    s32 *ids;
    s32 count;
    s32 x4C;
    s32 x50;
    const char *text2;
    s32 x58;
    s32 x5C;
    s32 x60;
    s32 x64;
    s32 x68;
} ItemPick;

static inline void pick_init(ItemPick *p, s32 *msgs, s32 *ids, s32 count, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->b.type = 7;
    p->msgs = msgs;
    p->ids = ids;
    p->count = count;
    p->text2 = text2;
    p->x4C = 0;
    p->x50 = 0;
    p->x58 = 0;
    p->x5C = 0;
    p->x60 = -1;
    p->x64 = 0;
}

extern u8 mp_button_prompt_screen_vtable_l00[];

/* Constructs a prompt screen with a title, a group selector and eight action buttons, and clears
   its auto-close flag. */
ButtonPromptScreen *mp_button_prompt_screen_init(ButtonPromptScreen *screen)
{
    ItemText title;

    mp_screen_new(screen);
    screen->vtable = mp_button_prompt_screen_vtable_l00;
    screen->x238 = 0xFFFFFFFF;
    screen->x23C = 0x1C;
    screen->gui_id_base = 0x3D000000;
    screen->x24C = (u8 *)screen + 0x26C;
    text_init(&title, screen->gui_id_base | 0xE, NULL);
    {
        s32 ids[4] = { screen->gui_id_base | 12, screen->gui_id_base | 11, screen->gui_id_base | 10, screen->gui_id_base | 9 };
        ItemGroup group;
        Item button0, button1, button2, button3, button4, button5, button6, button7;
        Desc d;
        Desc *dp;

        group_init(&group, screen->gui_id_base | 3, 4, ids);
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
    screen->auto_close = 0;
    return screen;
}
