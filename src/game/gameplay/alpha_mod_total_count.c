#include "common.h"
#include "names/game.h"
extern int func_00549BB8(char *, int), alpha_mod_allows_weapon(int, int), alpha_mod_installed_count(char *, int, int);
/* Returns the total number of alpha mods of a kind: spares plus those fitted to every weapon
   from 2 to 19 that accepts it. */
int alpha_mod_total_count(char *inventory, int mod)
{
    int total = func_00549BB8(inventory, mod);
    int weapon;
    for (weapon = 2; weapon < 20; weapon++) {
        if (alpha_mod_allows_weapon(weapon, mod))
            total += alpha_mod_installed_count(inventory, weapon, mod);
    }
    return total;
}
