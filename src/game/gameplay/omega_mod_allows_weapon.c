#include "common.h"
#include "names/game.h"
typedef struct {
    u8 prefix[9];
    u8 items[10];
    u8 rest[37];
} Record;
extern Record *omega_mod_def_get(s32);
/* Returns 1 if the omega mod's definition lists the weapon among the ten it can be fitted to. */
s32 omega_mod_allows_weapon(s32 weapon, s32 mod)
{
    Record def = *omega_mod_def_get(mod);
    s32 i;
    for (i = 0; i < 10; i++)
        if (def.items[i] == weapon)
            return 1;
    return 0;
}
