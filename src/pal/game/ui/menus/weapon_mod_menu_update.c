#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct State {
    s32 phase, unknown04;
    u32 flags;
    s32 choice, mode;
} State;
extern u8 weapon_mod_menus[];
extern s32 gui_context_current_pal(void);
extern void gui_id_base_clear(void *descriptor);
extern void weapon_mod_menu_update_weapon_list(void);
extern void weapon_mod_menu_update_alpha_mods(void);
extern void weapon_mod_menu_update_omega_mods(void);
extern void ui_box_hide_pal(s32 context, s32 channel);
extern void ui_box_clear_corners(s32 context, s32 channel);
extern void ui_box_set_corners_pal(s32 context, s32 channel, s32 enabled);
extern void weapon_mod_menu_request_refresh(void);
extern void weapon_mod_menu_refresh_weapon_info(void);
extern void weapon_mod_menu_refresh_mod_slots(void);
extern void weapon_mod_menu_refresh_omega_mods(void);
extern void weapon_mod_menu_refresh_alpha_mods(void);
extern void weapon_mod_menu_refresh_weapon_icon(void);
extern void weapon_mod_menu_scroll_tabs(void);
extern void weapon_mod_menu_refresh_prompt(void);

/* Per-frame update of the weapon mod screen: runs the handler for the current phase (weapon
   list, alpha mods, omega mods or closing) and then every refresh requested by the flag bits. */
void weapon_mod_menu_update(void *descriptor)
{
    s32 context = gui_context_current_pal();
    State *state = (State *)((u32)weapon_mod_menus + (u32)context * 0x74u);

    switch (state->phase) {
    case 0:
        state->phase = 1;
        break;
    case 1:
        weapon_mod_menu_update_weapon_list();
        break;
    case 2:
        weapon_mod_menu_update_alpha_mods();
        break;
    case 3:
        weapon_mod_menu_update_omega_mods();
        break;
    case 4:
        gui_id_base_clear(descriptor);
        break;
    }
    if (state->phase == 1) {
        if (state->mode == 0) {
            ui_box_hide_pal(context, 2);
            ui_box_clear_corners(context, 1);
            ui_box_set_corners_pal(context, 0, 1);
        } else {
            ui_box_hide_pal(context, 2);
            ui_box_clear_corners(context, 0);
            ui_box_set_corners_pal(context, 1, 1);
        }
    } else {
        ui_box_clear_corners(context, 0);
        ui_box_clear_corners(context, 1);
    }
    if (state->flags & 1)
        weapon_mod_menu_request_refresh();
    if (state->flags & 2)
        weapon_mod_menu_refresh_weapon_info();
    if (state->flags & 0x10)
        weapon_mod_menu_refresh_mod_slots();
    if (state->flags & 0x40)
        weapon_mod_menu_refresh_omega_mods();
    if (state->flags & 0x20)
        weapon_mod_menu_refresh_alpha_mods();
    if (state->flags & 4)
        weapon_mod_menu_refresh_weapon_icon();
    if (state->flags & 8)
        weapon_mod_menu_scroll_tabs();
    if (state->flags & 0x80)
        weapon_mod_menu_refresh_prompt();
}
