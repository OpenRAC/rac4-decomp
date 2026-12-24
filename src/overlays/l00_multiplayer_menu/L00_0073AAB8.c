/* cflags: -O2 -G8 */
#include "common.h"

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

typedef struct Menu {
    u8 pad0[0x58];
    void *x58;
    u8 pad5C[0x238 - 0x5C];
    u32 x238;
    s32 x23C;
    s32 x240;
    u8 pad244[0x24C - 0x244];
    void *x24C;
    u8 pad250[0x18];
    u8 x268;
} Menu;

extern void *func_L00_0071AEF0(void *);
extern void func_L00_0071ADF0(void *, u32, s32, char *);
extern void func_L00_0071AE38(void *, u32, s32, s32, s32, s32);
extern void func_L00_0071AFE8(Menu *, Desc *);
extern const char *func_0045E038(s32 id);

static inline void item_init(Item *it, u32 id, s32 msg, const char *text)
{
    it->type = -1;
    func_L00_0071ADF0(it, id, msg, (char *)text);
}

static inline void label_init(ItemText *p, u32 id, s32 msg, const char *text, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(&p->b, id, msg, (s32)text, msg2, (s32)text2);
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

extern u8 D_L00_004BD1A0[];
extern const char D_L00_00221110[], D_L00_00221118[];
extern char *func_0011AFC8(char *, const char *, u32);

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
        func_0011AFC8(p->b.text, label, sizeof(p->b.text) - 1);
        p->b.text[sizeof(p->b.text) - 1] = 0;
    } else {
        p->b.text[0] = 0;
    }
    p->msg2 = msg;
    p->b.type = 10;
    if (text) {
        func_0011AFC8(p->text2, text, sizeof(p->text2) - 1);
        p->text2[sizeof(p->text2) - 1] = 0;
    } else {
        p->text2[0] = 0;
    }
}

static inline void set_button(Item *p, u32 id, s32 msg, const char *text)
{
    p->id = id;
    p->msg = msg;
    if (text) {
        func_0011AFC8(p->text, text, sizeof(p->text) - 1);
        p->text[sizeof(p->text) - 1] = 0;
    } else {
        p->text[0] = 0;
    }
}

static inline void init_buttons(Item *p, s32 total)
{
    s32 i;

    for (i = total - 1; i != -1; --i) {
        button_init(p, 0xFFFFFFFF, 0, NULL);
        ++p;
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

/* Build the five column headings, ten row buttons and ten rows of four cells of the results table. */
Menu *func_L00_0073AAB8(Menu *self)
{
    ItemText timer, a, b, c, d;
    ItemBar bar;
    Item button;
    Item buttons[10];
    ItemText headers[5];
    ItemText cells[40];
    s32 i, j;

    func_L00_0071AEF0(self);
    self->x58 = D_L00_004BD1A0;
    self->x238 = 0xFFFFFFFF;
    self->x240 = 0x44000000;
    self->x23C = 20;
    self->x24C = (u8 *)self + 0x3C4;
    label_init(&timer, 0xFFFFFFFF, 0x44000033, func_0045E038(0x17E0), self->x240 | 0x2E, D_L00_00221110);
    label_init(&a, 0xFFFFFFFF, self->x240 | 0x37, D_L00_00221118, self->x240 | 0x32, D_L00_00221118);
    label_init(&b, 0xFFFFFFFF, self->x240 | 0x36, D_L00_00221118, self->x240 | 0x31, D_L00_00221118);
    label_init(&c, 0xFFFFFFFF, self->x240 | 0x35, D_L00_00221118, self->x240 | 0x30, D_L00_00221118);
    label_init(&d, 0xFFFFFFFF, self->x240 | 0x34, D_L00_00221118, self->x240 | 0x2F, D_L00_00221118);
    bar_init(&bar, 0, -1, 0);
    button_init(&button, 2, self->x240 | 0x2D, func_0045E038(0x1297));
    init_buttons(buttons, 10);
    init_labels(headers, 5);
    init_labels(cells, 40);
    {
        s32 ids[5] = { 111, 110, 109, 108, 107 };
        const char *names[5] = {
            func_0045E038(0x1332), func_0045E038(0x1336), func_0045E038(0x1337),
            func_0045E038(0xF37), func_0045E038(0x2ED9)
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
                self->x240 | 0x6A, self->x240 | 0x69, self->x240 | 0x68, self->x240 | 0x67, self->x240 | 0x66,
                self->x240 | 0x65, self->x240 | 0x64, self->x240 | 0x63, self->x240 | 0x62, self->x240 | 0x61
            };

            for (i = 0; i < 10; i++) {
                set_button(&buttons[i], buttonIds[i], buttonMsgs[i], D_L00_00221118);
                desc.items[7 + i] = &buttons[i];
            }
        }
        for (i = 0; i < 5; i++) {
            set_text(&headers[i], 0xFFFFFFFF, 0, NULL, self->x240 | ids[i], names[i]);
            desc.items[17 + i] = &headers[i].b;
            for (j = 0; j < 10; j++) {
                s32 k = j * 4 + i;
                set_text(&cells[k], 0xFFFFFFFF, 0, NULL, self->x240 | rowIds[j][i], NULL);
                desc.items[22 + k] = &cells[k].b;
            }
        }
        desc.count = 62;
        func_L00_0071AFE8(self, dp);
    }
    return self;
}
