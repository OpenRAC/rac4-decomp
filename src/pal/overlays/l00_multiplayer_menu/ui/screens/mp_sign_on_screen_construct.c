#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Item {
    s32 type;
    u32 id;
    s32 msg;
    char text[0x34];
} Item;

typedef struct ItemSep {
    Item b;
    s32 msg2;
    s32 x44;
    u8 x48;
} ItemSep;

typedef struct ItemList {
    Item b;
    s32 msg2;
    s32 count;
    s32 *opts;
    s32 x4C;
    s32 x50;
} ItemList;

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

typedef struct SignOnScreen {
    u8 pad0[0x58];
    void *vtable;
    u8 pad5C[0x238 - 0x5C];
    u32 x238;
    s32 x23C;
    s32 gui_id_base;
    u8 pad244[0x24C - 0x244];
    void *x24C;
} SignOnScreen;

extern void *mp_screen_new(void *);
extern void mp_widget_desc_set(Item *, u32, s32, char *);
extern void mp_text_row_desc_set(void *, u32, s32, s32, s32, s32);
extern void mp_screen_create_widgets(void *, Desc *);
extern const char *text_get(s32);
extern u8 D_004BC348[];
extern char menu_table_blank_text[];

static inline void item_init(Item *it, u32 id, s32 msg, char *text)
{
    it->type = -1;
    mp_widget_desc_set(it, id, msg, text);
}

static inline void text_init(ItemText *p, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set(&p->b, 0xFFFFFFFF, 0, 0, msg2, (s32)text2);
}

static inline void sep_init(ItemSep *p, s32 msg2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->msg2 = msg2;
    p->b.type = 4;
    p->x44 = -1;
    p->x48 = 0;
}

static inline void list_init(ItemList *p, u32 id, s32 msg, char *text, s32 msg2, s32 count, s32 *opts)
{
    item_init(&p->b, id, msg, text);
    p->msg2 = msg2;
    p->b.type = 0xC;
    p->count = count;
    p->opts = opts;
    p->x4C = 0;
    p->x50 = 0;
}

/* Sets up the menu header, then builds a separator, a five-id list, five text items and the descriptor of seven. */
SignOnScreen *mp_sign_on_screen_construct(SignOnScreen *menu)
{
    ItemSep A;

    mp_screen_new(menu);
    menu->vtable = D_004BC348;
    menu->x238 = 0xFFFFFFFF;
    menu->x23C = 0x10;
    menu->gui_id_base = 0x5A000000;
    menu->x24C = (u8 *)menu + 0x260;

    sep_init(&A, 0);
    {
        s32 list_ids[5] = {
            menu->gui_id_base | 0x1B, menu->gui_id_base | 0x1A, menu->gui_id_base | 0x19, menu->gui_id_base | 0x18, menu->gui_id_base | 0x17,
        };
        ItemList B;
        ItemText C, D, E, F, G;
        Desc layout;
        Desc *layout_ptr;

        list_init(&B, 0xFFFFFFFF, 0, 0, menu->gui_id_base | 0xB, 5, list_ids);
        text_init(&C, menu->gui_id_base | 0x16, text_get(0x1259));
        text_init(&D, menu->gui_id_base | 0x15, text_get(0x125B));
        text_init(&E, menu->gui_id_base | 0x14, menu_table_blank_text);
        text_init(&F, menu->gui_id_base | 0x13, text_get(0x125D));
        text_init(&G, menu->gui_id_base | 0x12, text_get(0x177));

        layout_ptr = &layout;
        item_init(&layout_ptr->b, 0xFFFFFFFF, 0, 0);
        layout_ptr->x40 = -1;
        layout.count = 7;
        layout.items[0] = &A.b;
        layout.items[1] = &B.b;
        layout.items[2] = &C.b;
        layout.items[3] = &D.b;
        layout.items[4] = &E.b;
        layout.items[5] = &F.b;
        layout.items[6] = &G.b;
        mp_screen_create_widgets(menu, layout_ptr);
    }
    return menu;
}
