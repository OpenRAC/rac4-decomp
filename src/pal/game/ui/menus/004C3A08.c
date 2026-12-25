#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x8];
    s32 flags;
    s32 selection;
    u8 pad10[0x74 - 0x10];
} State;

typedef struct {
    s32 f0;
    s32 f4;
} Type1;

typedef struct {
    s32 first, second, third;
} Resource;

typedef struct {
    u8 pad0[0x14];
    u16 f14;
} Type2;

extern State weapon_mod_menus[];
extern Type1 D_003D2308[];
extern Resource D_003D21F0[];
extern s32 D_00221980;
extern s32 D_00221988;

extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern s32 func_004978C0(s32 i);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern u32 func_004C3820(s32 choice);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern u8 func_0054A7E0(s32 base, s32 i);
extern s32 func_004989F0(s32 kind);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern void *func_00549B00(s32 arg0);
extern s32 gui_element_set_image_index(u32 id, s32 amount);

/* Refreshes the 9 menu entries, shows or hides the entries of the owner's selected item, then clears bit 0x40 of the owner state flags. */
void func_004C3A08__pal(void) {
    s32 owner = gui_context_current();
    State *state = &weapon_mod_menus[owner];
    u8 *hero = local_hero_get(owner);
    s32 slot = func_004978C0(state->selection);
    s32 item;
    s32 i;

    for (i = 0; i < 9; i++) {
        gui_element_set_color(ui_id_offset(&D_00221988, D_003D2308[i].f0), func_004C3820(i));
    }
    item = func_0054A7E0(*(s32 *)(hero + 0x26E4), slot);
    if (item != 0) {
        s32 kind = func_004989F0(item);

        gui_element_set_visible(ui_id_offset(&D_00221980, D_003D21F0[state->selection].third), 1);
        gui_element_set_color(ui_id_offset(&D_00221980, D_003D21F0[state->selection].third), kind);
        gui_element_set_visible(ui_id_offset(&D_00221980, 0x58), 1);
        gui_element_set_image_index(ui_id_offset(&D_00221980, 0x58), ((Type2 *)func_00549B00(item))->f14);
        gui_element_set_color(ui_id_offset(&D_00221980, 0x58), kind);
    } else {
        gui_element_set_visible(ui_id_offset(&D_00221980, D_003D21F0[state->selection].third), 0);
        gui_element_set_visible(ui_id_offset(&D_00221980, 0x58), 0);
    }
    state->flags &= ~0x40;
}
