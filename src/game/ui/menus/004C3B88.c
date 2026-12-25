#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    char pad[8];
    s32 flags;
    s32 choice;
    s32 other;
    s32 omega_cursor;
    char rest[0x5C];
} State;
typedef struct {
    char pad[0x26E4];
    void *equipment;
} Player;
extern State weapon_mod_menus[];
extern s32 gui_context_current(void);
extern Player *local_hero_get(s32);
extern s32 func_004978C0(s32);
extern s32 func_0054A7E0(void *, s32);
extern s32 omega_mod_equip(void *, s32, s32);
extern s32 omega_mod_remove(void *, s32, s32);
extern void func_00497980(s32);
/* If the chosen omega mod differs from the one on the selected weapon, applies it, or removes
   the current one for choice 0, then plays sound 22 and sets flag bit 6. */
void func_004C3B88(void)
{
    State *menu;
    Player *hero;
    s32 weapon;
    s32 context = gui_context_current();
    menu = &weapon_mod_menus[context];
    hero = local_hero_get(context);
    weapon = func_004978C0(menu->choice);
    if (func_0054A7E0(hero->equipment, weapon) != menu->omega_cursor) {
        if (menu->omega_cursor)
            omega_mod_equip(hero->equipment, weapon, menu->omega_cursor);
        else
            omega_mod_remove(hero->equipment, weapon, 1);
        func_00497980(22);
        menu->flags |= 64;
    }
}
