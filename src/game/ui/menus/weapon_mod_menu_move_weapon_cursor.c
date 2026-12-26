#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    char pad[8];
    s32 flags;
    s32 choice;
    char rest[0x64];
} State;
extern State weapon_mod_menus[];
extern s32 gui_context_current(void);
extern void weapon_mod_menu_unhighlight_weapon(void);
extern void weapon_mod_menu_highlight_weapon(void);
extern s32 weapon_mod_menu_weapon_slot_owned(s32);
extern s32 index_step_apply(s32 *, s32, s32, void (*)(void), void (*)(void), s32 (*)(s32));
extern void ui_play_sound(s32);
extern void weapon_mod_menu_fill_mod_slots(void);
/* Moves the weapon cursor among the ten slots in direction a. On a move it plays sound 15,
   refreshes the mod widgets and sets flag bit 0. */
void weapon_mod_menu_move_weapon_cursor(s32 direction)
{
    State *menu = &weapon_mod_menus[gui_context_current()];
    if (index_step_apply(&menu->choice, 10, direction, weapon_mod_menu_unhighlight_weapon, weapon_mod_menu_highlight_weapon, weapon_mod_menu_weapon_slot_owned)) {
        ui_play_sound(15);
        weapon_mod_menu_fill_mod_slots();
        menu->flags |= 1;
    }
}
