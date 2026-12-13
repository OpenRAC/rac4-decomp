#include "common.h"

#include "pal/menu_descriptor.h"

extern u8 D_L00_004BD2A0[];
extern const char D_L00_002211D8[], D_L00_002211E0[];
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

static inline void init_rows(Item *p, s32 total)
{
    s32 i;

    for (i = total - 1; i != -1; --i) {
        button_init(p, 0xFFFFFFFF, 0, NULL);
        ++p;
    }
}

static inline void set_row(Item *p, u32 id, s32 msg, const char *text)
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

static inline void init_labels(ItemText *p, s32 total)
{
    s32 i;

    for (i = total - 1; i != -1; --i) {
        text_init(p, 0, NULL);
        ++p;
    }
}

/* Build the five headings, row buttons and ten rows of the results table. */
Menu *func_L00_0073F170(Menu *self)
{
    ItemText timer, a, b, c, d;
    ItemBar bar;
    Item button;
    Item rows[10];
    ItemText headers[5];
    ItemText cells[40];
    s32 i, j;

    func_L00_0071AEF0(self);
    self->x58 = D_L00_004BD2A0;
    self->x238 = 0xFFFFFFFF;
    self->x240 = 0x44000000;
    self->x23C = 20;
    self->x24C = (u8 *)self + 0x3C4;
    label_init(&timer, 0xFFFFFFFF, 0x44000033, func_0045E850(0x17E0), self->x240 | 0x2E, D_L00_002211D8);
    label_init(&a, 0xFFFFFFFF, self->x240 | 0x37, D_L00_002211E0, self->x240 | 0x32, D_L00_002211E0);
    label_init(&b, 0xFFFFFFFF, self->x240 | 0x36, D_L00_002211E0, self->x240 | 0x31, D_L00_002211E0);
    label_init(&c, 0xFFFFFFFF, self->x240 | 0x35, D_L00_002211E0, self->x240 | 0x30, D_L00_002211E0);
    label_init(&d, 0xFFFFFFFF, self->x240 | 0x34, D_L00_002211E0, self->x240 | 0x2F, D_L00_002211E0);
    bar_init(&bar, 0, -1, 0);
    button_init(&button, 2, self->x240 | 0x2D, func_0045E850(0x1297));
    init_rows(rows, 10);
    init_labels(headers, 5);
    init_labels(cells, 40);
    {
        s32 ids[5] = { 111, 110, 109, 108, 107 };
        const char *names[5] = {
            func_0045E850(0x1332), func_0045E850(0x1336), func_0045E850(0x1337),
            func_0045E850(0xF37), func_0045E850(0x2ED9)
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
            s32 buttons[10] = { 21, 20, 19, 18, 17, 16, 15, 14, 13, 12 };
            s32 messages[10] = {
                self->x240 | 106, self->x240 | 105, self->x240 | 104, self->x240 | 103,
                self->x240 | 102, self->x240 | 101, self->x240 | 100, self->x240 | 99,
                self->x240 | 98, self->x240 | 97
            };

            for (i = 0; i < 10; i++) {
                set_row(&rows[i], buttons[i], messages[i], D_L00_002211E0);
                desc.items[7 + i] = &rows[i];
            }
        }
        for (i = 0; i < 5; i++) {
            set_text(&headers[i], 0xFFFFFFFF, 0, NULL, self->x240 | ids[i], names[i]);
            desc.items[17 + i] = &headers[i].b;
            /* Retail uses five columns with a four-cell stride. The last
               column overlaps the next row, and its final access runs past
               both arrays into adjacent stack storage on the EE. */
            for (j = 0; j < 10; j++) {
                s32 k = j * 4 + i;
                set_text(&cells[k], 0xFFFFFFFF, 0, NULL, self->x240 | rowIds[j][i], NULL);
                desc.items[22 + k] = &cells[k].b;
            }
        }
        desc.count = 62;
        func_L00_0071EE50(self, dp);
    }
    return self;
}
