/* cflags: -O2 -G8 */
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

typedef struct WidgetListDesc {
    Item b;
    s32 x40;
    s32 count;
    Item *items[96];
} WidgetListDesc;

typedef struct MpResultsMenu {
    u8 pad0[0x58];
    void *vtable;
    u8 pad5C[0x238 - 0x5C];
    u32 x238;
    s32 x23C;
    s32 element_id_base;
    u8 pad244[0x24C - 0x244];
    void *x24C;
    u8 pad250[0x18];
    u8 x268;
} MpResultsMenu;

extern void *mp_screen_new(void *);
extern void mp_widget_desc_set(void *, u32, s32, char *);
extern void mp_text_row_desc_set(void *, u32, s32, s32, s32, s32);
extern void mp_screen_create_widgets(MpResultsMenu *, WidgetListDesc *);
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

extern u8 mp_results_vtable_l00[];
extern const char mp_results_initial_timer_text[], mp_results_blank_text_l00[];
extern char *libc_strncpy(char *, const char *, u32);

typedef struct {
    Item b;
    s32 msg2;
    s32 x44;
    u8 x48;
} ItemBar;

static inline void bar_init(ItemBar *p, s32 msg, s32 value, u8 flags)
{
    item_init(&p->b, 0xFFFFFFFF, 0, NULL);
    p->b.type = 4;
    p->msg2 = msg;
    p->x44 = value;
    p->x48 = flags;
}

static inline void set_text(ItemText *p, u32 id, s32 first, const char *label, s32 msg, const char *text)
{
    p->b.id = id;
    p->b.msg = first;
    if (label) {
        libc_strncpy(p->b.text, label, sizeof(p->b.text) - 1);
        p->b.text[sizeof(p->b.text) - 1] = 0;
    } else {
        p->b.text[0] = 0;
    }
    p->msg2 = msg;
    p->b.type = 10;
    if (text) {
        libc_strncpy(p->text2, text, sizeof(p->text2) - 1);
        p->text2[sizeof(p->text2) - 1] = 0;
    } else {
        p->text2[0] = 0;
    }
}

static inline void init_labels(ItemText *p, s32 total)
{
    s32 i;

    for (i = total - 1; i != -1; --i) {
        text_init(p, 0, NULL);
        ++p;
    }
}

/* Builds the results table screen: five column headings, ten rows of cells and the timer, bar
   and button items. Returns the screen. */
MpResultsMenu *mp_results_init(MpResultsMenu *menu)
{
    ItemText timer, label_a, label_b, label_c, label_d;
    ItemBar bar;
    Item button;
    ItemText headers[5];
    ItemText cells[50];
    s32 i, j;

    mp_screen_new(menu);
    menu->vtable = mp_results_vtable_l00;
    menu->x238 = 0xFFFFFFFF;
    menu->element_id_base = 0x44000000;
    menu->x23C = 20;
    menu->x24C = (u8 *)menu + 0x504;
    label_init(&timer, 0xFFFFFFFF, 0x44000033, text_get(0x17E0), menu->element_id_base | 0x2E, mp_results_initial_timer_text);
    label_init(&label_a, 0xFFFFFFFF, menu->element_id_base | 0x37, mp_results_blank_text_l00, menu->element_id_base | 0x32, mp_results_blank_text_l00);
    label_init(&label_b, 0xFFFFFFFF, menu->element_id_base | 0x36, mp_results_blank_text_l00, menu->element_id_base | 0x31, mp_results_blank_text_l00);
    label_init(&label_c, 0xFFFFFFFF, menu->element_id_base | 0x35, mp_results_blank_text_l00, menu->element_id_base | 0x30, mp_results_blank_text_l00);
    label_init(&label_d, 0xFFFFFFFF, menu->element_id_base | 0x34, mp_results_blank_text_l00, menu->element_id_base | 0x2F, mp_results_blank_text_l00);
    bar_init(&bar, 0, -1, 0);
    button_init(&button, 2, menu->element_id_base | 0x2D, mp_results_blank_text_l00);
    init_labels(headers, 5);
    init_labels(cells, 50);
    {
        s32 heading_ids[5] = { 111, 110, 109, 108, 107 };
        const char *heading_names[5] = {
            text_get(0x1332), text_get(0x1336), text_get(0x1337),
            text_get(0xF37), text_get(0x2ED9)
        };
        s32 cell_ids[10][5] = {
            { 106, 96, 86, 75, 65 },
            { 105, 95, 85, 74, 64 },
            { 104, 94, 84, 73, 63 },
            { 103, 93, 83, 72, 62 },
            { 102, 92, 81, 71, 61 },
            { 101, 91, 80, 70, 60 },
            { 100, 90, 79, 69, 59 },
            { 99, 89, 78, 68, 58 },
            { 98, 88, 77, 67, 57 },
            { 97, 87, 76, 66, 56 },
        };
        WidgetListDesc desc;
        WidgetListDesc *dp = &desc;

        item_init(&dp->b, 0xFFFFFFFF, 0, NULL);
        dp->x40 = -1;
        desc.count = 0;
        desc.items[0] = &timer.b;
        desc.items[1] = &label_a.b;
        desc.items[2] = &label_b.b;
        desc.items[3] = &label_c.b;
        desc.items[4] = &label_d.b;
        desc.items[5] = &bar.b;
        desc.items[6] = &button;
        for (i = 0; i < 5; i++) {
            set_text(&headers[i], 0xFFFFFFFF, 0, NULL, menu->element_id_base | heading_ids[i], heading_names[i]);
            desc.items[7 + i] = &headers[i].b;
            for (j = 0; j < 10; j++) {
                s32 k = j * 5 + i;
                set_text(&cells[k], 0xFFFFFFFF, 0, NULL, menu->element_id_base | cell_ids[j][i], NULL);
                desc.items[12 + k] = &cells[k].b;
            }
        }
        desc.count = 62;
        mp_screen_create_widgets(menu, dp);
    }
    return menu;
}
