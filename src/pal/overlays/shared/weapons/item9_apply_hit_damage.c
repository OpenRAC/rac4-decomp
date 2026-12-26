#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern s16 weapon_get_omega_mod(u8 *a0, s32 a1);
extern void *weapon_def_get(s32 arg0, s32 arg1);
extern s32 alpha_mod_installed_count(const u8 *inventory, s32 slot, s32 kind);
extern int moby_damage_sphere(void *, float, u128, int, float, float, int, int, int);
extern f32 damage_bonus_per_mod_full;

/* Builds damage flags from the state of item 9 (probably the modifications fitted to it) and
   calls the damage routine at the given point with a multiplier that grows with the count of
   modification 4. */
void item9_apply_hit_damage(u8 *moby, u128 vec, f32 arg)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 flags = 0x800;
    u8 level;
    s32 count;

    if (weapon_get_omega_mod(*(u8 **)(*(u8 **)(vars + 0xB0) + 0x26E4), 9) == 3) {
        flags |= 0x800000;
    }
    if (weapon_get_omega_mod(*(u8 **)(*(u8 **)(vars + 0xB0) + 0x26E4), 9) == 7) {
        flags |= 0x80;
    }
    if (weapon_get_omega_mod(*(u8 **)(*(u8 **)(vars + 0xB0) + 0x26E4), 9) == 8) {
        flags |= 0x40;
    }
    if (weapon_get_omega_mod(*(u8 **)(*(u8 **)(vars + 0xB0) + 0x26E4), 9) == 6) {
        flags |= 0x100;
    }
    if (weapon_get_omega_mod(*(u8 **)(*(u8 **)(vars + 0xB0) + 0x26E4), 9) == 5) {
        flags |= 0x400;
    }
    level = ((u8 *)weapon_def_get(9, 0))[0x2F];
    count = alpha_mod_installed_count(*(u8 **)(*(u8 **)(vars + 0xB0) + 0x26E4), 9, 4);
    if (count > 0) {
        flags |= 0x20;
        level += count;
    }
    moby_damage_sphere(moby, 0.3f, vec, flags, arg, ((f32)count * damage_bonus_per_mod_full + 1.0f) * 0.5f, 1, level, 0);
}
