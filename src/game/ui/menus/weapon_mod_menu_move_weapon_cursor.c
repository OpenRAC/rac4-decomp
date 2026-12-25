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
extern s32 func_004C2F28(s32);
extern s32 func_004976C8(s32 *, s32, s32, void (*)(void), void (*)(void), s32 (*)(s32));
extern void func_00497980(s32);
extern void func_004C2610(void);
/* Moves the weapon cursor among the ten slots in direction a. On a move it plays sound 15,
   refreshes the mod widgets and sets flag bit 0. */
void weapon_mod_menu_move_weapon_cursor(s32 direction)
{
    State *menu = &weapon_mod_menus[gui_context_current()];
    if (func_004976C8(&menu->choice, 10, direction, weapon_mod_menu_unhighlight_weapon, weapon_mod_menu_highlight_weapon, func_004C2F28)) {
        func_00497980(15);
        func_004C2610();
        menu->flags |= 1;
    }
}
