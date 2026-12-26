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

typedef struct PlayerPickerMenu {
    u8 pad0[0x58];
    void *vtable;
    u8 pad5C[0x23C - 0x5C];
    s32 x23C;
    s32 gui_id_base;
    u8 pad244[0x24C - 0x244];
    void *x24C;
    u8 pad250[0x260 - 0x250];
    u8 x260;
    u8 pad261[0x378 - 0x261];
    char names1[64][15];
    char *list1[64];
    u8 pad838[0x944 - 0x838];
    char names2[64][15];
    char *list2[64];
    u8 padE04[0xE64 - 0xE04];
    f32 xE64;
    f32 xE68;
} PlayerPickerMenu;

extern void *mp_screen_new(PlayerPickerMenu *);
extern void mp_widget_desc_set(Item *, u32, s32, const char *);
extern void mp_text_row_desc_set(void *, u32, s32, s32, s32, s32);
extern void mp_screen_create_widgets(PlayerPickerMenu *, Desc *);
extern const char *text_get(s32 id);
extern u8 player_picker_menu_vtable[];

/* Resets a menu item's type to -1 and initializes it with an id, a message and a text. */
static inline void item_init(Item *it, u32 id, s32 msg, const char *text)
{
    it->type = -1;
    mp_widget_desc_set(it, id, msg, text);
}

/* Initializes a two-line menu item with no id and only its second message and text. */
static inline void text_init(ItemText *p, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set(&p->b, 0xFFFFFFFF, 0, 0, msg2, (s32)text2);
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

#define MENU_ID(k) (self->gui_id_base | (k))
#define LABEL(k) func_0045E038(k)

/* Constructs a screen with a title, a six-entry selector and two labels, and points its two
   lists of 64 name pointers at their 15-byte buffers. Probably the player picker screen. */
PlayerPickerMenu *player_picker_menu_construct(PlayerPickerMenu *self)
{
    ItemText title;
    s32 i;

    mp_screen_new(self);
    self->vtable = player_picker_menu_vtable;
    self->x23C = 0x1E;
    self->gui_id_base = 0x55000000;
    self->x24C = (u8 *)self + 0xE6C;

    text_init(&title, MENU_ID(0x22), 0);
    {
        s32 msgs[6] = { MENU_ID(0x20), MENU_ID(0x1F), MENU_ID(0x1E), MENU_ID(0x1D), MENU_ID(0x1C), MENU_ID(0x1B) };
        s32 ids[6] = { 0x14, 0x13, 0x12, 0x11, 0x10, 0xF };
        ItemSelect selection;
        ItemText firstLabel;
        ItemText secondLabel;
        Desc desc;
        Desc *list;
        select_init(&selection, msgs, ids, 6);
        text_init(&firstLabel, MENU_ID(0x1A), LABEL(0x23C6));
        text_init(&secondLabel, MENU_ID(0x17), LABEL(0x23C1));

        list = &desc;
        item_init(&list->b, 0xFFFFFFFF, 0, 0);
        list->x40 = -1;
        desc.count = 4;
        desc.items[1] = &selection.b;
        desc.items[2] = &firstLabel.b;
        desc.items[3] = &secondLabel.b;
        desc.items[0] = &title.b;
        mp_screen_create_widgets(self, list);
    }
    self->x260 = 0;
    for (i = 0; i < 64; i++) {
        self->list2[i] = self->names2[i];
    }
    for (i = 0; i < 64; i++) {
        self->list1[i] = self->names1[i];
    }
    self->xE64 = self->xE68 = -1.0f;
    return self;
}
