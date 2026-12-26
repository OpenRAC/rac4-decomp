#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x8];
    s32 flags;
    s32 selection;
    u8 pad10[0x74 - 0x10];
} State;

typedef struct {
    s32 icon_element;
    s32 f4;
} WeaponModWidgets;

typedef struct {
    s32 first, second, third;
} Resource;

typedef struct {
    u8 pad0[0x14];
    u16 image;
} OmegaModDef;

extern State weapon_mod_menus[];
extern WeaponModWidgets weapon_mod_menu_omega_widgets[];
extern Resource weapon_mod_menu_weapon_widgets[];
extern s32 D_00221880;
extern s32 D_00221888;

extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern s32 weapon_menu_slot_get_weapon(s32 i);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern u32 weapon_mod_menu_omega_mod_color(s32 choice);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern u8 weapon_get_omega_mod(s32 base, s32 i);
extern s32 ui_palette_get_omega_mod_color(s32 kind);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern void *omega_mod_def_get(s32 arg0);
extern s32 gui_element_set_image_index(u32 id, s32 amount);

/* Refreshes the 9 menu entries, shows or hides the entries of the owner's selected item, then clears bit 0x40 of the owner state flags. */
void weapon_mod_menu_refresh_omega_mods(void) {
    s32 owner = gui_context_current();
    State *state = &weapon_mod_menus[owner];
    u8 *hero = local_hero_get(owner);
    s32 slot = weapon_menu_slot_get_weapon(state->selection);
    s32 item;
    s32 i;

    for (i = 0; i < 9; i++) {
        gui_element_set_color(ui_id_offset(&D_00221888, weapon_mod_menu_omega_widgets[i].icon_element), weapon_mod_menu_omega_mod_color(i));
    }
    item = weapon_get_omega_mod(*(s32 *)(hero + 0x26E4), slot);
    if (item != 0) {
        s32 kind = ui_palette_get_omega_mod_color(item);

        gui_element_set_visible(ui_id_offset(&D_00221880, weapon_mod_menu_weapon_widgets[state->selection].third), 1);
        gui_element_set_color(ui_id_offset(&D_00221880, weapon_mod_menu_weapon_widgets[state->selection].third), kind);
        gui_element_set_visible(ui_id_offset(&D_00221880, 0x58), 1);
        gui_element_set_image_index(ui_id_offset(&D_00221880, 0x58), ((OmegaModDef *)omega_mod_def_get(item))->image);
        gui_element_set_color(ui_id_offset(&D_00221880, 0x58), kind);
    } else {
        gui_element_set_visible(ui_id_offset(&D_00221880, weapon_mod_menu_weapon_widgets[state->selection].third), 0);
        gui_element_set_visible(ui_id_offset(&D_00221880, 0x58), 0);
    }
    state->flags &= ~0x40;
}
