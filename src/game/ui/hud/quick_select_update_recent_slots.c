#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 ui_palette_get_omega_mod_color(s32 kind);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 quick_select_get_highlighted_weapon(void);
extern void quick_select_set_weapon_icon(s32 slot, s32 kind);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_element_set_color(s32, s32);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern s32 weapon_get_omega_mod(void *, s32);
extern s32 recent_weapons[][3];
extern s32 quick_select_widgets;

// Updates the three slot widgets of the current player from its loadout entries.
void quick_select_update_recent_slots(void)
{
    s32 index = gui_context_current();
    u8 *obj = local_hero_get(index);
    s32 kind = quick_select_get_highlighted_weapon();
    s32 n = weapon_get_omega_mod(*(void **)(obj + 0x26E4), kind);

    s32 i;

    quick_select_set_weapon_icon(ui_id_offset(&quick_select_widgets, 0x33), kind);
    gui_element_set_visible(ui_id_offset(&quick_select_widgets, 0x34), n > 0);
    gui_element_set_color(ui_id_offset(&quick_select_widgets, 0x34), ui_palette_get_omega_mod_color(n));

    for (i = 1; i < 3; i++) {
        s32 id = i + 0x27;
        quick_select_set_weapon_icon(ui_id_offset(&quick_select_widgets, i + 0x25), recent_weapons[index][i]);
        n = weapon_get_omega_mod(*(void **)(obj + 0x26E4), recent_weapons[index][i]);
        gui_element_set_visible(ui_id_offset(&quick_select_widgets, id), n > 0);
        gui_element_set_color(ui_id_offset(&quick_select_widgets, id), ui_palette_get_omega_mod_color(n));
    }
}
