#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 func_L00_005A38F8(u128 *, u128 *, s32, u8 *, s32);
extern void beam_weapon_append_target(u8 *object, s32 param_a, s32 param_b);
extern s32 u32_list_contains(s32, s32, u8 *);
extern s32 beam_weapon_is_target_excluded(u8 *arg0, s32 arg1, s32 arg2);
extern u8 *coll_hit_moby[];

/* Casts a line between two points and appends the moby it hits to the list unless it is excluded
   or eight targets are already held; a moby not yet among the stored targets is also added to
   the weapon. */
void beam_weapon_add_target_on_line(u8 *moby, u128 line_start, u128 line_end, s32 arg3, u8 **list, s32 *count) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *target;

    if (func_L00_005A38F8(&line_start, &line_end, 0x85, moby, 0) == 0) {
        return;
    }
    target = coll_hit_moby[0];
    if (beam_weapon_is_target_excluded(target, (s32)list, *count) != 0) {
        return;
    }
    if (vars[4] >= 8) {
        return;
    }
    list[*count] = target;
    (*count)++;
    if (u32_list_contains((s32)(vars + 0x20), vars[4], target) != 0) {
        return;
    }
    beam_weapon_append_target(moby, (s32)target, *(s16 *)(target + 0xBC));
}
