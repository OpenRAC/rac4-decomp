#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_L00_005DE048(void *, s32, void *);
extern void *energy_bolt_spawn(void *, s32, void *, s32, s32, s32, s32, f32);
extern u8 *match_rules;
f32 D_00220CC4 = 20.0f;

/* Fires a projectile from the given barrel's joint at speed D_00220CC4, passing the target only
   when the option at +0x22 is set, then stores the other barrel's index. */
void func_L41_003BEE28(void *moby, s32 arg1, s32 arg2, s32 barrel, s32 arg4, u32 arg5) {
    u32 buf[4];
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    u8 *shot;
    *(s32 *)(vars + 0x248) = barrel;
    func_L00_005DE048(moby, barrel + 2, buf);
    shot = energy_bolt_spawn(moby, arg1, buf, 0x801, arg2, 1, *(s8 *)(match_rules + 0x22) ? arg4 : 0, D_00220CC4);
    if (shot != 0 && arg5 != 0xFFFFFFFF) *(s32 *)(shot + 0x90) = arg5;
    *(s32 *)(vars + 0x248) ^= 1;
}
