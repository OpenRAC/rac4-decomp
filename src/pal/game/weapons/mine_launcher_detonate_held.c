#include "common.h"
#include "names/pal/game.h"

extern void weapon_remove_ammo(s32, s32, s32);
extern void mine_explode(s32, u8 *, s32);
extern u8 *weapon_def_get_pal(s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern void func_00474368(u8 *, s32, s32);

/* When the moby's private data names a hero: takes one round of weapon 6, blows up the mine the
   data points at, restarts the reload time (shortened by upgrades) and changes the moby's state. */
void mine_launcher_detonate_held(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *state_vars;
    f32 delay;
    s32 upgrade_count;
    s32 mine;

    if (*(u8 **)(vars + 0xC) != NULL) {
        mine = *(s32 *)(vars + 0);
        weapon_remove_ammo(*(s32 *)(*(u8 **)(vars + 0xC) + 0x26E4), 6, 1);
        mine_explode(mine, *(u8 **)(vars + 0xC), 1);
        state_vars = *(u8 **)(moby + 0xAC);
        delay = *(f32 *)(weapon_def_get_pal(6, 0) + 0x4C);
        upgrade_count = alpha_mod_installed_count(*(s32 *)(*(u8 **)(state_vars + 0xC) + 0x26E4), 6, 1);
        if (upgrade_count != 0) {
            delay *= 1.0f - upgrade_count * 0.05f;
        }
        delay *= 2.0f;
        *(s16 *)(state_vars + 6) = (*(s16 *)(state_vars + 4) = delay * 50.0f) * 0.85f;
        *(f32 *)(*(u8 **)(state_vars + 0xC) + 0x3EC) = delay;
        *(s32 *)(vars + 0) = 0;
        func_00474368(moby, 6, -1);
    }
}
