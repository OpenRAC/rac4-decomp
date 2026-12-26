#include "common.h"
#include "names/game.h"
extern char *special_mod_def_get(int);
extern int special_mod_remove(char *, int, int), special_mod_is_owned(char *, int), special_mod_remove_owned(char *, int);
/* Fits an owned special mod to its weapon, removing the current one first and taking the new one
   out of the owned slots. Returns 1 on success. */
int special_mod_equip(char *inventory, int mod)
{
    if (((u32)mod - 1) < 6) {
        int weapon = *(unsigned char *)(special_mod_def_get(mod) + 8);
        special_mod_remove(inventory, weapon, 1);
        if (special_mod_is_owned(inventory, mod) || mod == 0) {
            *(unsigned char *)(inventory + weapon * 0x44 + 0xA40) = mod;
            special_mod_remove_owned(inventory, mod);
            return 1;
        }
    }
    return 0;
}
