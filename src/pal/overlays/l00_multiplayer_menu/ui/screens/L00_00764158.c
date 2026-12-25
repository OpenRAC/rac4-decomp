#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Item {
    s32 type;
    u32 id;
    s32 msg;
    char text[0x34];
} Item;

typedef struct ItemSlider {
    Item b;
    s32 msg2;
    s32 x44;
    f32 x48;
    f32 x4C;
    f32 x50;
    f32 x54;
    s32 x58;
} ItemSlider;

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
    u8 pad5C[0x23C - 0x5C];
    s32 x23C;
    s32 x240;
    u8 pad244[0x24C - 0x244];
    void *x24C;
} Menu;

extern void *mp_screen_new(void *arg0);
extern void mp_widget_desc_set(void *arg0, u32 arg1, s32 arg2, char *arg3);
extern void func_L00_0071AE38(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, s32 text_b);
extern void func_L00_0071EE50(Menu *, Desc *);
extern s32 func_L00_00764E60(void);
extern const char *func_0045E850(s32 id);
extern u8 D_004C00E0[];
extern char mp_menu_empty_text[];

static inline void item_init(Item *it, u32 id, s32 msg, char *text)
{
    it->type = -1;
    mp_widget_desc_set(it, id, msg, text);
}

static inline void slider_init(ItemSlider *p, u32 id, s32 msg, char *text, s32 msg2, s32 x44, f32 x48, f32 x4C, f32 x50, f32 x54, s32 x58)
{
    item_init(&p->b, id, msg, text);
    p->msg2 = msg2;
    p->b.type = 3;
    p->x44 = x44;
    p->x48 = x48;
    p->x4C = x4C;
    p->x50 = x50;
    p->x54 = x54;
    p->x58 = x58;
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

// Set up the menu object, build its slider and 36 text items on the stack and hand them to func_L00_0071EE50.
Menu *func_L00_00764158(Menu *self)
{
    ItemSlider slider;
    ItemText T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10, T11, T12, T13, T14, T15, T16, T17, T18, T19, T20, T21, T22, T23, T24, T25, T26, T27, T28, T29, T30, T31, T32, T33, T34, T35;
    Desc desc;
    Desc *desc_ptr;

    mp_screen_new(self);
    self->x58 = D_004C00E0;
    self->x240 = 0x54000000;
    self->x23C = 0x25;
    self->x24C = (u8 *)self + 0xBCC8;

    slider_init(&slider, 0x30, 0, 0, self->x240 | 0x2F, func_L00_00764E60(), 0.0f, 1.0f, 0.0f, 1.0f, 0x70B6AB9E);
    text_init(&T0, self->x240 | 0x60, mp_menu_empty_text);
    text_init(&T1, self->x240 | 0x5F, func_0045E850(0x2447));
    text_init(&T2, self->x240 | 0x5E, mp_menu_empty_text);
    text_init(&T3, self->x240 | 0x5D, func_0045E850(0x3441));
    text_init(&T4, self->x240 | 0x5C, mp_menu_empty_text);
    text_init(&T5, self->x240 | 0x5B, func_0045E850(0x3442));
    text_init(&T6, self->x240 | 0x5A, mp_menu_empty_text);
    text_init(&T7, self->x240 | 0x59, func_0045E850(0x3441));
    text_init(&T8, self->x240 | 0x58, mp_menu_empty_text);
    text_init(&T9, self->x240 | 0x57, mp_menu_empty_text);
    text_init(&T10, self->x240 | 0x56, mp_menu_empty_text);
    label_init(&T11, 0x25, self->x240 | 0x55, mp_menu_empty_text, 0, 0);
    label_init(&T12, 0x24, self->x240 | 0x54, mp_menu_empty_text, 0, 0);
    label_init(&T13, 0x23, self->x240 | 0x53, mp_menu_empty_text, 0, 0);
    label_init(&T14, 0x22, self->x240 | 0x51, mp_menu_empty_text, 0, 0);
    label_init(&T15, 0x21, self->x240 | 0x50, mp_menu_empty_text, 0, 0);
    label_init(&T16, 0x20, self->x240 | 0x4F, mp_menu_empty_text, 0, 0);
    label_init(&T17, 0x1F, self->x240 | 0x4E, mp_menu_empty_text, 0, 0);
    label_init(&T18, 0x1E, self->x240 | 0x4D, mp_menu_empty_text, 0, 0);
    label_init(&T19, 0x1D, self->x240 | 0x4C, mp_menu_empty_text, 0, 0);
    label_init(&T20, 0x1C, self->x240 | 0x4B, mp_menu_empty_text, 0, 0);
    label_init(&T21, 0x12, self->x240 | 0x4A, mp_menu_empty_text, self->x240 | 0x40, mp_menu_empty_text);
    label_init(&T22, 0x11, self->x240 | 0x49, mp_menu_empty_text, self->x240 | 0x3F, mp_menu_empty_text);
    label_init(&T23, 0x10, self->x240 | 0x48, mp_menu_empty_text, self->x240 | 0x3E, mp_menu_empty_text);
    label_init(&T24, 0xF, self->x240 | 0x47, mp_menu_empty_text, self->x240 | 0x3D, mp_menu_empty_text);
    label_init(&T25, 0xE, self->x240 | 0x46, mp_menu_empty_text, self->x240 | 0x3C, mp_menu_empty_text);
    label_init(&T26, 0xD, self->x240 | 0x45, mp_menu_empty_text, self->x240 | 0x3B, mp_menu_empty_text);
    label_init(&T27, 0xC, self->x240 | 0x44, mp_menu_empty_text, self->x240 | 0x3A, mp_menu_empty_text);
    label_init(&T28, 0xB, self->x240 | 0x43, mp_menu_empty_text, self->x240 | 0x39, mp_menu_empty_text);
    label_init(&T29, 0xA, self->x240 | 0x42, mp_menu_empty_text, self->x240 | 0x38, mp_menu_empty_text);
    label_init(&T30, 0x9, self->x240 | 0x41, mp_menu_empty_text, self->x240 | 0x37, mp_menu_empty_text);
    text_init(&T31, self->x240 | 0x36, func_0045E850(0xF68));
    text_init(&T32, self->x240 | 0x35, func_0045E850(0x23C5));
    text_init(&T33, self->x240 | 0x34, func_0045E850(0x23BF));
    text_init(&T34, self->x240 | 0x33, func_0045E850(0x23C6));
    text_init(&T35, self->x240 | 0x32, func_0045E850(0x23C1));

    desc_ptr = &desc;
    item_init(&desc_ptr->b, 0xFFFFFFFF, 0, 0);
    desc_ptr->x40 = -1;
    desc.count = 0x25;
    desc.items[0] = &T0.b;
    desc.items[1] = &slider.b;
    desc.items[2] = &T1.b;
    desc.items[3] = &T2.b;
    desc.items[4] = &T3.b;
    desc.items[5] = &T4.b;
    desc.items[6] = &T5.b;
    desc.items[7] = &T6.b;
    desc.items[8] = &T7.b;
    desc.items[9] = &T8.b;
    desc.items[10] = &T9.b;
    desc.items[11] = &T10.b;
    desc.items[12] = &T11.b;
    desc.items[13] = &T12.b;
    desc.items[14] = &T13.b;
    desc.items[15] = &T14.b;
    desc.items[16] = &T15.b;
    desc.items[17] = &T16.b;
    desc.items[18] = &T17.b;
    desc.items[19] = &T18.b;
    desc.items[20] = &T19.b;
    desc.items[21] = &T20.b;
    desc.items[22] = &T21.b;
    desc.items[23] = &T22.b;
    desc.items[24] = &T23.b;
    desc.items[25] = &T24.b;
    desc.items[26] = &T25.b;
    desc.items[27] = &T26.b;
    desc.items[28] = &T27.b;
    desc.items[29] = &T28.b;
    desc.items[30] = &T29.b;
    desc.items[31] = &T30.b;
    desc.items[32] = &T31.b;
    desc.items[33] = &T32.b;
    desc.items[34] = &T33.b;
    desc.items[35] = &T34.b;
    desc.items[36] = &T35.b;
    func_L00_0071EE50(self, desc_ptr);
    return self;
}
