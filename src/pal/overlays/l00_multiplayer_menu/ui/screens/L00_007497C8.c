#include "common.h"

#include "pal/menu_descriptor.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern u8 D_L00_004BDE68[];
extern const char D_L00_002212E8[], D_L00_002212F0[];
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
Menu *func_L00_007497C8(Menu *menu)
{
    ItemText timer, a, b, c, d;
    ItemBar bar;
    Item button;
    ItemText headers[5];
    ItemText cells[50];
    s32 i, j;

    mp_screen_new(menu);
    menu->x58 = D_L00_004BDE68;
    menu->x238 = 0xFFFFFFFF;
    menu->x240 = 0x44000000;
    menu->x23C = 20;
    menu->x24C = (u8 *)menu + 0x504;
    label_init(&timer, 0xFFFFFFFF, 0x44000033, func_0045E850(0x17E0), menu->x240 | 0x2E, D_L00_002212E8);
    label_init(&a, 0xFFFFFFFF, menu->x240 | 0x37, D_L00_002212F0, menu->x240 | 0x32, D_L00_002212F0);
    label_init(&b, 0xFFFFFFFF, menu->x240 | 0x36, D_L00_002212F0, menu->x240 | 0x31, D_L00_002212F0);
    label_init(&c, 0xFFFFFFFF, menu->x240 | 0x35, D_L00_002212F0, menu->x240 | 0x30, D_L00_002212F0);
    label_init(&d, 0xFFFFFFFF, menu->x240 | 0x34, D_L00_002212F0, menu->x240 | 0x2F, D_L00_002212F0);
    bar_init(&bar, 0, -1, 0);
    button_init(&button, 2, menu->x240 | 0x2D, D_L00_002212F0);
    init_labels(headers, 5);
    init_labels(cells, 50);
    {
        s32 ids[5] = { 111, 110, 109, 108, 107 };
        const char *names[5] = {
            func_0045E850(0x1332), func_0045E850(0x1336), func_0045E850(0x1337),
            func_0045E850(0xF37), func_0045E850(0x2ED9)
        };
        s32 rowIds[10][5] = {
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
        for (i = 0; i < 5; i++) {
            set_text(&headers[i], 0xFFFFFFFF, 0, NULL, menu->x240 | ids[i], names[i]);
            desc.items[7 + i] = &headers[i].b;
            for (j = 0; j < 10; j++) {
                s32 k = j * 5 + i;
                set_text(&cells[k], 0xFFFFFFFF, 0, NULL, menu->x240 | rowIds[j][i], NULL);
                desc.items[12 + k] = &cells[k].b;
            }
        }
        desc.count = 62;
        func_L00_0071EE50(menu, dp);
    }
    return menu;
}
