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

typedef struct WidgetListDesc {
    Item b;
    s32 x40;
    s32 count;
    Item *items[96];
} WidgetListDesc;

typedef struct MpJoinMenu {
    u8 pad0[0x58];
    void *vtable;
    u8 pad5C[0x238 - 0x5C];
    u32 x238;
    s32 x23C;
    s32 element_id_base;
    u8 pad244[0x24C - 0x244];
    void *x24C;
} MpJoinMenu;

extern void *mp_screen_new(void *arg0);
extern void mp_widget_desc_set(void *arg0, u32 arg1, s32 arg2, char *arg3);
extern void mp_text_row_desc_set(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, s32 text_b);
extern void mp_screen_create_widgets(MpJoinMenu *, WidgetListDesc *);
extern const char *text_get(s32 id);
extern u8 mp_join_vtable_l00[];

static inline void item_init(Item *it, u32 id, s32 msg, char *text)
{
    it->type = -1;
    mp_widget_desc_set(it, id, msg, text);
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

/* Builds the split-screen player join screen from 23 text items and hands them to the menu
   builder. Returns the screen. */
MpJoinMenu *mp_join_init(MpJoinMenu *menu)
{
    ItemText T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10, T11, T12, T13, T14, T15, T16, T17, T18, T19, T20, T21, T22;
    WidgetListDesc desc;
    WidgetListDesc *desc_ptr;

    mp_screen_new(menu);
    menu->vtable = mp_join_vtable_l00;
    menu->x238 = 0xFFFFFFFF;
    menu->element_id_base = 0x52000000;
    menu->x23C = 23;
    menu->x24C = (u8 *)menu + 0x29C;

    text_init(&T0, menu->element_id_base | 0x28, "");
    text_init(&T1, menu->element_id_base | 0x27, "");
    text_init(&T2, menu->element_id_base | 0x16, text_get(0x2418));
    text_init(&T3, menu->element_id_base | 0x15, text_get(0x3018));
    text_init(&T4, menu->element_id_base | 0x14, text_get(0x3019));
    text_init(&T5, menu->element_id_base | 0x13, text_get(0x342C));
    text_init(&T6, menu->element_id_base | 0x12, text_get(0x23C1));
    text_init(&T7, menu->element_id_base | 0x25, "");
    text_init(&T8, menu->element_id_base | 0x21, "");
    text_init(&T9, menu->element_id_base | 0x1D, "");
    text_init(&T10, menu->element_id_base | 0x19, "");
    text_init(&T11, menu->element_id_base | 0x24, "");
    text_init(&T12, menu->element_id_base | 0x20, "");
    text_init(&T13, menu->element_id_base | 0x1C, "");
    text_init(&T14, menu->element_id_base | 0x18, "");
    text_init(&T15, menu->element_id_base | 0x26, text_get(0x301A));
    text_init(&T16, menu->element_id_base | 0x22, text_get(0x301B));
    text_init(&T17, menu->element_id_base | 0x1E, text_get(0x301C));
    text_init(&T18, menu->element_id_base | 0x1A, text_get(0x301D));
    text_init(&T19, menu->element_id_base | 0x23, "");
    text_init(&T20, menu->element_id_base | 0x1F, "");
    text_init(&T21, menu->element_id_base | 0x1B, "");
    text_init(&T22, menu->element_id_base | 0x17, "");

    desc_ptr = &desc;
    item_init(&desc_ptr->b, 0xFFFFFFFF, 0, 0);
    desc_ptr->x40 = -1;
    desc.count = 23;
    desc.items[0] = &T0.b;
    desc.items[1] = &T1.b;
    desc.items[2] = &T2.b;
    desc.items[3] = &T3.b;
    desc.items[4] = &T4.b;
    desc.items[5] = &T5.b;
    desc.items[6] = &T6.b;
    desc.items[7] = &T7.b;
    desc.items[8] = &T8.b;
    desc.items[9] = &T9.b;
    desc.items[10] = &T10.b;
    desc.items[11] = &T11.b;
    desc.items[12] = &T12.b;
    desc.items[13] = &T13.b;
    desc.items[14] = &T14.b;
    desc.items[15] = &T15.b;
    desc.items[16] = &T16.b;
    desc.items[17] = &T17.b;
    desc.items[18] = &T18.b;
    desc.items[19] = &T19.b;
    desc.items[20] = &T20.b;
    desc.items[21] = &T21.b;
    desc.items[22] = &T22.b;
    mp_screen_create_widgets(menu, desc_ptr);
    return menu;
}
