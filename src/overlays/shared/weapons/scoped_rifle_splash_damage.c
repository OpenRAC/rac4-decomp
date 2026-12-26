/* cflags: -O2 -G8 -Wa,-G0 -Wuninitialized */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"
typedef unsigned long long u128;
extern int weapon_get_omega_mod(int, int);
extern unsigned char *weapon_def_get(int, int);
extern int alpha_mod_installed_count(int, int, int);
extern void moby_damage_sphere(void *, u128, int, int, float, float, float, int, int);

/* Damages what is near a position for a shot of weapon 5: the flags follow the omega mod fitted,
   and the fourth alpha mod's count adds to the strength, the count passed on and the flags. The
   radius is 0.3 and scale sets the damage. */
void scoped_rifle_splash_damage(void *weapon, u128 position, float damage) {
    char *pvars = *(char **)((char *)weapon + 0xAC);
    int flags = 0x801;
    unsigned char base_count;
    int mod_count;
    if (weapon_get_omega_mod(*(int *)(*(char **)(pvars + 0x40) + 0x26E4), 5) == 3)
        flags = 0x800801;
    if (weapon_get_omega_mod(*(int *)(*(char **)(pvars + 0x40) + 0x26E4), 5) == 7)
        flags |= 0x80;
    if (weapon_get_omega_mod(*(int *)(*(char **)(pvars + 0x40) + 0x26E4), 5) == 8)
        flags |= 0x40;
    if (weapon_get_omega_mod(*(int *)(*(char **)(pvars + 0x40) + 0x26E4), 5) == 6)
        flags |= 0x100;
    if (weapon_get_omega_mod(*(int *)(*(char **)(pvars + 0x40) + 0x26E4), 5) == 5)
        flags |= 0x400;
    base_count = weapon_def_get(5, 0)[0x2F];
    mod_count = alpha_mod_installed_count(*(int *)(*(char **)(pvars + 0x40) + 0x26E4), 5, 4);
    if (mod_count > 0) {
        flags |= 0x20;
        base_count += mod_count;
    }
    moby_damage_sphere(weapon, position, flags, 1, .3f, damage, (float)(mod_count + 1), base_count, 0);
}
