#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 phase;
    s32 unk4;
    s32 flags;
    u8 pad0C[0xC];
    s32 selected;
    u8 pad1C[0x3C];
    s8 slots[10];
    u8 pad62[0x12];
} WeaponModMenu;

typedef struct {
    s32 id;
    s32 x4;
} ModSlotWidget;

typedef struct {
    u8 pad00[0x1C];
    u16 text;
} Item;

extern WeaponModMenu weapon_mod_menus[];
extern s32 D_00221980;
extern s32 D_00221988;
extern ModSlotWidget weapon_mod_menu_slot_elements[];
extern ModSlotWidget weapon_mod_menu_weapon_mod_icons[];
extern s32 gui_context_current(void);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_visible(s32 handle, s32 enabled);
extern s32 gui_element_set_image_index(s32 handle, u32 value);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern void *alpha_mod_def_get(s32 arg0);

// Refreshes the ten slot rows of the current menu state: each row pair is
// shown when its slot byte is nonzero; empty slots get text 0x754B in colour
// 0x80404040, filled ones get the item's text in 0x80808080, with the second
// row coloured 0x80D0D0D0 when phase is 2 and the selected index is slot - 1.
// Clears flag 0x10 afterwards.
void weapon_mod_menu_refresh_mod_slots(void)
{
    WeaponModMenu *state = weapon_mod_menus + gui_context_current();
    s32 i;

    for (i = 0; i < 10; i++) {
        s32 slot = state->slots[i];

        gui_element_set_visible(ui_id_offset(&D_00221980, weapon_mod_menu_slot_elements[i].id), state->slots[i] != 0);
        gui_element_set_visible(ui_id_offset(&D_00221988, weapon_mod_menu_weapon_mod_icons[i].id), state->slots[i] != 0);
        if (slot <= 0) {
            gui_element_set_image_index(ui_id_offset(&D_00221980, weapon_mod_menu_slot_elements[i].id), 0x754B);
            gui_element_set_color(ui_id_offset(&D_00221980, weapon_mod_menu_slot_elements[i].id), 0x80404040);
            gui_element_set_image_index(ui_id_offset(&D_00221988, weapon_mod_menu_weapon_mod_icons[i].id), 0x754B);
            gui_element_set_color(ui_id_offset(&D_00221988, weapon_mod_menu_weapon_mod_icons[i].id), 0x80404040);
        } else {
            gui_element_set_image_index(ui_id_offset(&D_00221980, weapon_mod_menu_slot_elements[i].id), ((Item *)alpha_mod_def_get(slot))->text);
            gui_element_set_image_index(ui_id_offset(&D_00221988, weapon_mod_menu_weapon_mod_icons[i].id), ((Item *)alpha_mod_def_get(slot))->text);
            gui_element_set_color(ui_id_offset(&D_00221980, weapon_mod_menu_slot_elements[i].id), 0x80808080);
            if (state->phase == 2 && state->selected == slot - 1) {
                gui_element_set_color(ui_id_offset(&D_00221988, weapon_mod_menu_weapon_mod_icons[i].id), 0x80D0D0D0);
            } else {
                gui_element_set_color(ui_id_offset(&D_00221988, weapon_mod_menu_weapon_mod_icons[i].id), 0x80808080);
            }
        }
    }
    state->flags &= ~0x10;
}
