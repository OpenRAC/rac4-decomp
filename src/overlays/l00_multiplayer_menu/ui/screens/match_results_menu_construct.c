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

typedef struct Desc {
    Item b;
    s32 x40;
    s32 count;
    Item *items[96];
} Desc;

typedef struct MatchResultsMenu {
    u8 pad0[0x58];
    void *vtable;
    u8 pad5C[0x238 - 0x5C];
    u32 x238;
    s32 x23C;
    s32 gui_id_base;
    u8 pad244[0x24C - 0x244];
    void *x24C;
    u8 pad250[0x18];
    u8 x268;
} MatchResultsMenu;

extern void *mp_screen_new(void *);
extern void mp_widget_desc_set(void *, u32, s32, char *);
extern void mp_text_row_desc_set(void *, u32, s32, s32, s32, s32);
extern void mp_screen_create_widgets(MatchResultsMenu *, Desc *);
extern const char *text_get(s32 id);

/* Resets a menu item's type to -1 and initializes it with an id, a message and a text. */
static inline void item_init(Item *it, u32 id, s32 msg, const char *text)
{
    it->type = -1;
    mp_widget_desc_set(it, id, msg, (char *)text);
}

/* Initializes a two-line menu item with its id and both of its messages and texts. */
static inline void label_init(ItemText *p, u32 id, s32 msg, const char *text, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set(&p->b, id, msg, (s32)text, msg2, (s32)text2);
}

/* Initializes a two-line menu item with no id and only its second message and text. */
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

/* Initializes a menu item as a plain button (type 0). */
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

extern u8 match_results_menu_vtable_l00[];
extern const char match_results_initial_timer_text[], match_results_empty_label_l00[];
extern char *libc_strncpy(char *, const char *, u32);

typedef struct {
    Item b;
    s32 msg2;
    s32 x44;
    u8 x48;
} ItemBar;

/* Initializes a type 4 menu item with its message, value and flags. */
static inline void bar_init(ItemBar *p, s32 msg, s32 value, u8 flags)
{
    item_init(&p->b, 0xFFFFFFFF, 0, NULL);
    p->b.type = 4;
    p->msg2 = msg;
    p->x44 = value;
    p->x48 = flags;
}

/* Fills a two-line menu item with an id, two messages and two texts, copied with truncation, and
   makes it type 10. */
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

/* Sets a menu item's id, message and text, truncating the text to fit. */
static inline void set_button(Item *p, u32 id, s32 msg, const char *text)
{
    p->id = id;
    p->msg = msg;
    if (text) {
        libc_strncpy(p->text, text, sizeof(p->text) - 1);
        p->text[sizeof(p->text) - 1] = 0;
    } else {
        p->text[0] = 0;
    }
}

/* Initializes a run of empty button items. */
static inline void init_buttons(Item *p, s32 total)
{
    s32 i;

    for (i = total - 1; i != -1; --i) {
        button_init(p, 0xFFFFFFFF, 0, NULL);
        ++p;
    }
}

/* Initializes a run of empty two-line text items. */
static inline void init_labels(ItemText *p, s32 total)
{
    s32 i;

    for (i = total - 1; i != -1; --i) {
        text_init(p, 0, NULL);
        ++p;
    }
}

/* Constructs the results screen: team rows, ten player row buttons, five column headings and ten
   rows of four cells. Returns the screen. */
MatchResultsMenu *match_results_menu_construct(MatchResultsMenu *self)
{
    ItemText timer, a, b, c, d;
    ItemBar bar;
    Item button;
    Item buttons[10];
    ItemText headers[5];
    ItemText cells[40];
    s32 i, j;

    mp_screen_new(self);
    self->vtable = match_results_menu_vtable_l00;
    self->x238 = 0xFFFFFFFF;
    self->gui_id_base = 0x44000000;
    self->x23C = 20;
    self->x24C = (u8 *)self + 0x3C4;
    label_init(&timer, 0xFFFFFFFF, 0x44000033, text_get(0x17E0), self->gui_id_base | 0x2E, match_results_initial_timer_text);
    label_init(&a, 0xFFFFFFFF, self->gui_id_base | 0x37, match_results_empty_label_l00, self->gui_id_base | 0x32, match_results_empty_label_l00);
    label_init(&b, 0xFFFFFFFF, self->gui_id_base | 0x36, match_results_empty_label_l00, self->gui_id_base | 0x31, match_results_empty_label_l00);
    label_init(&c, 0xFFFFFFFF, self->gui_id_base | 0x35, match_results_empty_label_l00, self->gui_id_base | 0x30, match_results_empty_label_l00);
    label_init(&d, 0xFFFFFFFF, self->gui_id_base | 0x34, match_results_empty_label_l00, self->gui_id_base | 0x2F, match_results_empty_label_l00);
    bar_init(&bar, 0, -1, 0);
    button_init(&button, 2, self->gui_id_base | 0x2D, text_get(0x1297));
    init_buttons(buttons, 10);
    init_labels(headers, 5);
    init_labels(cells, 40);
    {
        s32 ids[5] = { 111, 110, 109, 108, 107 };
        const char *names[5] = {
            text_get(0x1332), text_get(0x1336), text_get(0x1337),
            text_get(0xF37), text_get(0x2ED9)
        };
        s32 rowIds[10][4] = {
            { 96, 86, 75, 65 },
            { 95, 85, 74, 64 },
            { 94, 84, 73, 63 },
            { 93, 83, 72, 62 },
            { 92, 81, 71, 61 },
            { 91, 80, 70, 60 },
            { 90, 79, 69, 59 },
            { 89, 78, 68, 58 },
            { 88, 77, 67, 57 },
            { 87, 76, 66, 56 },
        };
        Desc desc;
        Desc *dp = &desc;

        item_init(&dp->b, 0xFFFFFFFF, 0, NULL);
        dp->x40 = -1;
        desc.count = 0;
        desc.items[0] = &timer.b;
        desc.items[1] = &a.b;
        desc.items[2] = &b.b;
        desc.items[3] = &c.b;
        desc.items[4] = &d.b;
        desc.items[5] = &bar.b;
        desc.items[6] = &button;
        {
            s32 buttonIds[10] = { 21, 20, 19, 18, 17, 16, 15, 14, 13, 12 };
            s32 buttonMsgs[10] = {
                self->gui_id_base | 0x6A, self->gui_id_base | 0x69, self->gui_id_base | 0x68, self->gui_id_base | 0x67, self->gui_id_base | 0x66,
                self->gui_id_base | 0x65, self->gui_id_base | 0x64, self->gui_id_base | 0x63, self->gui_id_base | 0x62, self->gui_id_base | 0x61
            };

            for (i = 0; i < 10; i++) {
                set_button(&buttons[i], buttonIds[i], buttonMsgs[i], match_results_empty_label_l00);
                desc.items[7 + i] = &buttons[i];
            }
        }
        for (i = 0; i < 5; i++) {
            set_text(&headers[i], 0xFFFFFFFF, 0, NULL, self->gui_id_base | ids[i], names[i]);
            desc.items[17 + i] = &headers[i].b;
            for (j = 0; j < 10; j++) {
                s32 k = j * 4 + i;
                set_text(&cells[k], 0xFFFFFFFF, 0, NULL, self->gui_id_base | rowIds[j][i], NULL);
                desc.items[22 + k] = &cells[k].b;
            }
        }
        desc.count = 62;
        mp_screen_create_widgets(self, dp);
    }
    return self;
}
