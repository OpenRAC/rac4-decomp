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

typedef struct ItemSelect {
    Item b;
    s32 *msgs;
    s32 *ids;
    s32 count;
    s32 x4C;
    s32 x50;
    s32 x54;
    s32 x58;
    s32 x5C;
    s32 x60;
    s32 x64;
} ItemSelect;

typedef struct Desc {
    Item b;
    s32 x40;
    s32 count;
    Item *items[96];
} Desc;

typedef struct ItemFloat {
    Item b;
    s32 msg2;
    s32 x44;
    s32 x48;
    f32 x4C;
    s32 x50;
    f32 x54;
    s32 x58;
} ItemFloat;

typedef struct GameDetailsMenu {
    u8 pad0[0x58];
    void *vtable;
    u8 pad5C[0x23C - 0x5C];
    s32 x23C;
    s32 gui_id_base;
    u8 pad244[0x24C - 0x244];
    void *x24C;
    u8 pad250[0x274 - 0x250];
    s32 x274;
    u8 pad278[0x2E4 - 0x278];
    s32 x2E4;
} GameDetailsMenu;

extern void *mp_screen_new(void *);
extern void mp_widget_desc_set(Item *, u32, s32, char *);
extern void mp_text_row_desc_set(void *, u32, s32, s32, s32, s32);
extern void mp_screen_create_widgets(GameDetailsMenu *, Desc *);
extern const char *text_get(s32 id);
extern s32 mp_eight_toggle_screen_label(s32);
extern s32 mp_four_toggle_screen_label(s32);
extern u8 game_details_menu_vtable[];
extern char game_details_blank_text[];

/* Resets a menu item's type to -1 and initializes it with an id, a message and a text. */
static inline void item_init(Item *it, u32 id, s32 msg, const char *text)
{
    it->type = -1;
    mp_widget_desc_set(it, id, msg, (char *)text);
}

/* Initializes a two-line menu item with no id and only its second message and text. */
static inline void text_init(ItemText *p, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set(p, 0xFFFFFFFF, 0, 0, msg2, (s32)text2);
}

/* Initializes a two-line menu item with no id and both of its messages and texts. */
static inline void text2_init(ItemText *p, s32 msg, const char *text, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set(p, 0xFFFFFFFF, msg, (s32)text, msg2, (s32)text2);
}

/* Initializes a selector menu item (type 7) with its message list, id list and entry count,
   nothing chosen. */
static inline void select_init(ItemSelect *p, s32 *msgs, s32 *ids, s32 count)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->b.type = 7;
    p->msgs = msgs;
    p->ids = ids;
    p->count = count;
    p->x4C = 0;
    p->x50 = 0;
    p->x54 = 0;
    p->x58 = 0;
    p->x5C = 0;
    p->x60 = -1;
    p->x64 = 0;
}

/* Initializes a type 3 menu item with a second message and a value, scale 1.0 and color
   0x70B6AB9E. */
static inline void float_init(ItemFloat *p, s32 msg2, s32 value)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->b.type = 3;
    p->msg2 = msg2;
    p->x44 = value;
    p->x48 = 0;
    p->x50 = 0;
    p->x4C = 1.0f;
    p->x54 = 1.0f;
    p->x58 = 0x70B6AB9E;
}

/* Constructs the game details screen: headings, two selectors, eight weapon and four vehicle
   icons, detail rows and a button, gathered in one item list. Returns the screen. */
GameDetailsMenu *game_details_menu_construct(GameDetailsMenu *self)
{
    ItemText A;
    ItemText B;

    mp_screen_new(self);
    self->vtable = game_details_menu_vtable;
    self->x23C = 0x13;
    self->gui_id_base = 0x42000000;
    self->x24C = (u8 *)self + 0x320;

    text_init(&A, self->gui_id_base | 0x66, text_get(0xFE6));
    text_init(&B, self->gui_id_base | 0x65, text_get(0x3424));
    {
        s32 ids2[10] = { 0x2A, 0x28, 0x27, 0x26, 0x25, 0x24, 0x23, 0x22, 0x21, 0x20 };
        s32 msgs2[10] = {
            self->gui_id_base | 0x64, self->gui_id_base | 0x63, self->gui_id_base | 0x62, self->gui_id_base | 0x61, self->gui_id_base | 0x60,
            self->gui_id_base | 0x5F, self->gui_id_base | 0x5E, self->gui_id_base | 0x5D, self->gui_id_base | 0x5C, self->gui_id_base | 0x5B
        };
        ItemSelect C;

        select_init(&C, msgs2, ids2, 10);
        {
            s32 msgs3[10] = {
                self->gui_id_base | 0x5A, self->gui_id_base | 0x59, self->gui_id_base | 0x58, self->gui_id_base | 0x57, self->gui_id_base | 0x56,
                self->gui_id_base | 0x55, self->gui_id_base | 0x54, self->gui_id_base | 0x53, self->gui_id_base | 0x51, self->gui_id_base | 0x50
            };
            ItemSelect D;
            ItemFloat F0;
            ItemFloat F1;
            ItemFloat F2;
            ItemFloat F3;
            ItemFloat F4;
            ItemFloat F5;
            ItemFloat F6;
            ItemFloat F7;
            ItemFloat F8;
            ItemFloat F9;
            ItemFloat F10;
            ItemFloat F11;
            ItemFloat F12;
            ItemText T0;
            ItemText T1;
            ItemText T2;
            ItemText T3;
            ItemText T4;
            ItemText T5;
            ItemText T6;
            ItemText T7;
            ItemText T8;
            ItemText T9;
            ItemText T10;
            ItemText T11;
            ItemText T12;
            Item I;
            ItemText U0;
            ItemText U1;
            ItemText U2;
            ItemText U3;
            Desc desc;
            Desc *list;

            select_init(&D, msgs3, 0, 10);
            float_init(&F0, self->gui_id_base | 0x4C, 0x7571);
            float_init(&F1, self->gui_id_base | 0x14, mp_eight_toggle_screen_label(0));
            float_init(&F2, self->gui_id_base | 0x13, mp_eight_toggle_screen_label(1));
            float_init(&F3, self->gui_id_base | 0x12, mp_eight_toggle_screen_label(2));
            float_init(&F4, self->gui_id_base | 0x11, mp_eight_toggle_screen_label(3));
            float_init(&F5, self->gui_id_base | 0x10, mp_eight_toggle_screen_label(4));
            float_init(&F6, self->gui_id_base | 0xF, mp_eight_toggle_screen_label(5));
            float_init(&F7, self->gui_id_base | 0xE, mp_eight_toggle_screen_label(6));
            float_init(&F8, self->gui_id_base | 0xD, mp_eight_toggle_screen_label(7));
            float_init(&F9, self->gui_id_base | 0xB, mp_four_toggle_screen_label(0));
            float_init(&F10, self->gui_id_base | 0xA, mp_four_toggle_screen_label(1));
            float_init(&F11, self->gui_id_base | 0x9, mp_four_toggle_screen_label(2));
            float_init(&F12, self->gui_id_base | 0x8, mp_four_toggle_screen_label(3));
            text2_init(&T0, self->gui_id_base | 0x4F, text_get(0xFE9), self->gui_id_base | 0x41, 0);
            text2_init(&T1, self->gui_id_base | 0x4E, text_get(0xFEA), self->gui_id_base | 0x40, 0);
            text2_init(&T2, self->gui_id_base | 0x4D, text_get(0xF52), self->gui_id_base | 0x3F, 0);
            text2_init(&T3, self->gui_id_base | 0x4B, text_get(0x1607), self->gui_id_base | 0x3E, 0);
            text2_init(&T4, self->gui_id_base | 0x4A, text_get(0x116D), self->gui_id_base | 0x3D, 0);
            text2_init(&T5, self->gui_id_base | 0x49, text_get(0x1656), self->gui_id_base | 0x3C, 0);
            text2_init(&T6, self->gui_id_base | 0x48, text_get(0xF41), self->gui_id_base | 0x3B, 0);
            text2_init(&T7, self->gui_id_base | 0x47, text_get(0xF37), self->gui_id_base | 0x3A, 0);
            text2_init(&T8, self->gui_id_base | 0x46, text_get(0x162B), self->gui_id_base | 0x39, 0);
            text2_init(&T9, self->gui_id_base | 0x45, game_details_blank_text, self->gui_id_base | 0x38, 0);
            text2_init(&T10, self->gui_id_base | 0x44, game_details_blank_text, self->gui_id_base | 0x37, 0);
            text2_init(&T11, self->gui_id_base | 0x43, game_details_blank_text, self->gui_id_base | 0x36, 0);
            text2_init(&T12, self->gui_id_base | 0x42, game_details_blank_text, self->gui_id_base | 0x35, 0);
            item_init(&I, 3, self->gui_id_base | 0x34, text_get(0xF8C));
            I.type = 0;
            text_init(&U0, self->gui_id_base | 0x33, text_get(0xFF0));
            text_init(&U1, self->gui_id_base | 0x32, text_get(0x160E));
            text_init(&U2, self->gui_id_base | 0x31, text_get(0x124));
            text_init(&U3, self->gui_id_base | 0x30, text_get(0xCD5));

            list = &desc;
            item_init(&list->b, 0xFFFFFFFF, 0, 0);
            list->x40 = -1;
            desc.count = 35;
            desc.items[0] = &A.b;
            desc.items[1] = &B.b;
            desc.items[2] = &C.b;
            desc.items[3] = &D.b;
            desc.items[4] = &F0.b;
            desc.items[5] = &F1.b;
            desc.items[6] = &F2.b;
            desc.items[7] = &F3.b;
            desc.items[8] = &F4.b;
            desc.items[9] = &F5.b;
            desc.items[10] = &F6.b;
            desc.items[11] = &F7.b;
            desc.items[12] = &F8.b;
            desc.items[13] = &F9.b;
            desc.items[14] = &F10.b;
            desc.items[15] = &F11.b;
            desc.items[16] = &F12.b;
            desc.items[17] = &T0.b;
            desc.items[18] = &T1.b;
            desc.items[19] = &T2.b;
            desc.items[20] = &T3.b;
            desc.items[21] = &T4.b;
            desc.items[22] = &T5.b;
            desc.items[23] = &T6.b;
            desc.items[24] = &T7.b;
            desc.items[25] = &T8.b;
            desc.items[26] = &T9.b;
            desc.items[27] = &T10.b;
            desc.items[28] = &T11.b;
            desc.items[29] = &T12.b;
            desc.items[30] = &I;
            desc.items[31] = &U0.b;
            desc.items[32] = &U1.b;
            desc.items[33] = &U2.b;
            desc.items[34] = &U3.b;
            mp_screen_create_widgets(self, list);
        }
    }
    self->x2E4 = 1;
    self->x274 = 0;
    return self;
}
