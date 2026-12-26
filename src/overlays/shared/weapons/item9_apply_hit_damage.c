/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern void func_L00_005E8188(s32, u128, s32, s32, f32, f32, s32, s32, f32);
extern u8 *func_L00_00700690(s32, s32);
extern s32 func_L00_007020F0(s32, s32, s32);
extern s32 func_L00_00702148(s32, s32);
extern f32 damage_bonus_per_mod[4];

/* Builds damage flags from the state of item 9 (probably the modifications fitted to it) and
   calls the damage routine at the given point with a multiplier that grows with the count of
   modification 4. */
void item9_apply_hit_damage(u8 *moby, u128 hit_point, f32 fparg0) {
    u8 *vars;
    s32 damage_flags;
    s32 mod_count;
    u8 temp_s0_2;

    vars = *(u8 **)(moby + 0xAC);
    damage_flags = 0x800;
    if ((func_L00_00702148(*(s32 *)(*(u8 **)(vars + 0xB0) + 0x26E4), 9) ^ 3) == 0) {
        damage_flags = 0x800800;
    }
    damage_flags = ((func_L00_00702148(*(s32 *)(*(u8 **)(vars + 0xB0) + 0x26E4), 9) ^ 7) == 0) ? (damage_flags | 0x80) : damage_flags;
    damage_flags = ((func_L00_00702148(*(s32 *)(*(u8 **)(vars + 0xB0) + 0x26E4), 9) ^ 8) == 0) ? (damage_flags | 0x40) : damage_flags;
    damage_flags = ((func_L00_00702148(*(s32 *)(*(u8 **)(vars + 0xB0) + 0x26E4), 9) ^ 6) == 0) ? (damage_flags | 0x100) : damage_flags;
    damage_flags = ((func_L00_00702148(*(s32 *)(*(u8 **)(vars + 0xB0) + 0x26E4), 9) ^ 5) == 0) ? (damage_flags | 0x400) : damage_flags;
    temp_s0_2 = func_L00_00700690(9, 0)[0x2F];
    mod_count = func_L00_007020F0(*(s32 *)(*(u8 **)(vars + 0xB0) + 0x26E4), 9, 4);
    if (mod_count > 0) {
        damage_flags |= 0x20;
        temp_s0_2 = temp_s0_2 + mod_count;
    }
    func_L00_005E8188((s32)moby, hit_point, damage_flags, 1, 0.3f, fparg0, temp_s0_2, 0,
                      (((f32)mod_count * damage_bonus_per_mod[0]) + 1.0f) * 0.5f);
}
