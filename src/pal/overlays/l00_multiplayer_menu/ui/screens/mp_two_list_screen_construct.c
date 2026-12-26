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

typedef struct OptionListItem {
    Item b;
    s32 msg2;
    s32 count;
    const char **opts;
    s32 x4C;
} OptionListItem;

typedef struct MenuLayoutDesc {
    Item b;
    s32 x40;
    s32 count;
    Item *items[96];
} MenuLayoutDesc;

typedef struct TwoListMenuInit {
    u8 pad0[0x58];
    void *vtable;
    u8 pad5C[0x23C - 0x5C];
    s32 x23C;
    s32 gui_id_base;
    u8 pad244[0x24C - 0x244];
    void *x24C;
    u8 pad250[0x268 - 0x250];
    s32 x268;
    s32 x26C;
    u8 pad270[0x278 - 0x270];
    f32 x278;
    f32 x27C;
} TwoListMenuInit;

extern void *mp_screen_new(void *);
extern void mp_widget_desc_set(Item *, u32, s32, char *);
extern void mp_screen_create_widgets(TwoListMenuInit *, MenuLayoutDesc *);
extern const char *text_get(s32 id);
extern const char *mp_get_team_name_text(s32);
extern s32 mp_skin_count(void);
extern s32 *mp_skin_names_get(void);
extern u8 mp_two_list_screen_vtable[];

static inline void item_init(Item *it, u32 id, s32 msg, char *text)
{
    it->type = -1;
    mp_widget_desc_set(it, id, msg, text);
}

static inline void list_init(OptionListItem *p, u32 id, s32 msg, char *text, s32 msg2, s32 count, const char **opts)
{
    item_init(&p->b, id, msg, text);
    p->msg2 = msg2;
    p->b.type = 2;
    p->count = count;
    p->opts = opts;
    p->x4C = 0;
}

// Build a menu with two option lists (ten fixed entries, then a counted list) and set its layout fields.
TwoListMenuInit *mp_two_list_screen_construct(TwoListMenuInit *menu)
{
    mp_screen_new(menu);
    menu->gui_id_base = 0x53000000;
    menu->x23C = 0x24;
    menu->x24C = (u8 *)menu + 0x280;
    menu->vtable = mp_two_list_screen_vtable;
    {
        const char *fixed_options[10] = {
            mp_get_team_name_text(0), mp_get_team_name_text(1), mp_get_team_name_text(2),
            mp_get_team_name_text(3), mp_get_team_name_text(4), mp_get_team_name_text(5),
            mp_get_team_name_text(6), mp_get_team_name_text(7), mp_get_team_name_text(8),
            mp_get_team_name_text(9)
        };
        OptionListItem fixed_list;
        OptionListItem counted_list;
        MenuLayoutDesc desc;
        MenuLayoutDesc *desc_ptr;

        list_init(&fixed_list, 0x10, menu->gui_id_base | 0x1A, (char *)text_get(0x1631), menu->gui_id_base | 0x18, 10, fixed_options);
        list_init(&counted_list, 0xD, menu->gui_id_base | 0x19, (char *)text_get(0x1632), menu->gui_id_base | 0x17,
                  mp_skin_count(), (const char **)mp_skin_names_get());

        desc_ptr = &desc;
        item_init(&desc_ptr->b, 0xFFFFFFFF, 0, 0);
        desc_ptr->x40 = -1;
        desc.count = 2;
        desc.items[0] = &fixed_list.b;
        desc.items[1] = &counted_list.b;
        mp_screen_create_widgets(menu, desc_ptr);
    }
    menu->x26C = 2;
    menu->x278 = 0.5f;
    menu->x27C = 0.5f;
    menu->x268 = 0;
    return menu;
}
