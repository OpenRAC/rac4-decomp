#include "common.h"
#include "names/game.h"

extern s32 func_004978C0(s32 i);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern int alpha_mod_total_count(s32 a, int b);
extern s32 alpha_mod_allows_weapon(s32 item, s32 mode);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern u8 D_30B7F8[];

/* Returns 1 when alpha mod arg0 + 1 can be picked for the selected weapon: the inventory holds
   it, it fits the weapon and, unless byte 0x62 of the menu is set, `alpha_mod_installed_count` is nonzero. */
s32 func_004C3310(s32 mod) {
    s32 result = 0;
    s32 context = gui_context_current();
    u8 *menu = D_30B7F8 + context * 0x74;
    u8 *hero = local_hero_get(context);
    s32 weapon = func_004978C0(*(s32 *)(menu + 0xC));

    if (menu[0x62] == 0) {
        if (alpha_mod_installed_count(*(s32 *)(hero + 0x26E4), weapon, mod + 1) == 0) {
            goto end;
        }
    }
    if (alpha_mod_total_count(*(s32 *)(hero + 0x26E4), mod + 1) != 0 && alpha_mod_allows_weapon(weapon, mod + 1) != 0) {
        goto found;
    }
end:
    return result;
found:
    result = 1;
    goto end;
}
