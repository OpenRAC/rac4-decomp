#include "common.h"

#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef int u128 __attribute__((mode(TI)));
extern s32 *hero_team_ignore_list_build(u8 *arg0);
extern s32 func_L00_007020F0(s32, s32, s32);
extern void *func_L00_005EEF50(u128, u128, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, s32 *, s32, s32, s32, s32);
extern u8 lob_weapon_search_params[];

/* Looks for a target in a cone along the hero's aim, whose width and range grow with a mod
   count, and stores the result at +0x44 of the moby's private data. */
void lob_weapon_find_target(u8 *moby, u8 *hero, u128 start) {
    u8 params[0x18];
    u8 result_point[0x10];
    u8 *vars;
    s32 *search_list;
    f32 mod_count;

    vars = *(u8 **)(moby + 0xAC);
    __builtin_memcpy(params, lob_weapon_search_params, 0x18);
    search_list = hero_team_ignore_list_build(hero);
    mod_count = (f32)func_L00_007020F0(*(s32 *)(hero + 0x26E4), 7, 3);
    *(s32 *)(vars + 0x44) = (s32)func_L00_005EEF50(start, *(u128 *)(hero + 0x5C0), ((mod_count * 0.01f) + 0.125f) * 3.1415927f, 0.78539819f, mod_count + 14.0f, result_point, 0, 0, (s32)search_list, 0.0f, 0.0f, 0, (s32 *)params, 1, *(s16 *)(hero + 0x2F8), 0, 0);
}
