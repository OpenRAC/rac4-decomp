#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 a, b, c, selection;
    char tail[0x64];
} State;
extern State weapon_mod_menus[];
extern s32 gui_context_current(void), func_004978C0(s32);
extern char *local_hero_get(s32);
extern s32 func_0054A7E0(void *, s32), omega_mod_is_owned(void *, s32), omega_mod_allows_weapon(s32, s32);
extern u32 func_00498918(s32, s32);
/* Returns the color for omega mod choice: a special color when it is the one on the selected
   weapon, gray when it is 0 or can be applied, and darker gray otherwise. */
u32 func_004C3820(s32 mod)
{
    s32 context = gui_context_current();
    State *menu = weapon_mod_menus + context;
    char *hero = local_hero_get(context);
    s32 weapon = func_004978C0(menu->selection);
    if (func_0054A7E0(*(void **)(hero + 0x26E4), weapon) == mod)
        return func_00498918(4, 3);
    if (!mod || (omega_mod_is_owned(*(void **)(hero + 0x26E4), mod) && omega_mod_allows_weapon(weapon, mod)))
        return 0x80808080;
    return 0x80404040;
}
