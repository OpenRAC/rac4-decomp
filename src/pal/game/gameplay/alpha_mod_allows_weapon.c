#include "common.h"
#include "pal/mode_definition_0054B050.h"
#include "names/pal/game.h"


/* Returns 1 if the alpha mod's definition lists the weapon among the ten it can be fitted to. */
s32 alpha_mod_allows_weapon(s32 weapon, s32 mod)
{
    PalModeDefinition definition;
    s32 i;

    definition = *alpha_mod_def_get(mod);
    for (i = 0; i < 10; i++) {
        if (definition.allowed[i] == weapon) {
            return 1;
        }
    }
    return 0;
}
