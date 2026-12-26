#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 hero_current_weapon_has_ammo(s32);
extern void weapon_landing_marker_draw(f32, void *, void *, s32, s32, s32);

/* Draws the marker where the launcher's throw will land, if there is one and the owner passes
   `hero_current_weapon_has_ammo`. */
void launcher_draw_landing_marker(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    if (vars != 0 && *(s32 *)(vars + 0x24) != 0 && hero_current_weapon_has_ammo(*(s32 *)(vars + 0x30)) != 0) {
        weapon_landing_marker_draw(1.0f, vars, vars + 0x10, 0, 1, 0);
    }
}
