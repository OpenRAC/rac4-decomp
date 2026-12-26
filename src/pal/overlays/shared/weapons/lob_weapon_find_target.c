#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Type1;

extern Type1 lob_weapon_search_params;
extern s32 *hero_team_ignore_list_build(u8 *arg0);
extern s32 alpha_mod_installed_count(const u8 *inventory, s32 slot, s32 kind);
extern s32 target_find_aim(u128, u128, u128 *, s32, s32, s32 *,
                         f32, f32, f32, f32, f32, s32, Type1 *, s32, s32, s32, s32);

/* Looks for a target in a cone along the hero's aim, whose width and range grow with a mod
   count, and stores the result at +0x44 of the moby's private data. */
void lob_weapon_find_target(u8 *moby, u8 *owner, u128 pos) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    Type1 tmpl = lob_weapon_search_params;
    u128 out;
    s32 *slot;
    f32 level;

    slot = hero_team_ignore_list_build(owner);
    level = alpha_mod_installed_count(*(u8 **)(owner + 0x26E4), 7, 3);
    *(s32 *)(vars + 0x44) = target_find_aim(pos, *(u128 *)(owner + 0x5C0), &out, 0, 0, slot,
                                          (level * 0.01f + 0.125f) * 3.1415927f, 0.7853982f,
                                          level + 14.0f, 0.0f, 0.0f, 0, &tmpl,
                                          1, *(s16 *)(owner + 0x2F8), 0, 0);
}
