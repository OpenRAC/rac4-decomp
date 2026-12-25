#include "common.h"
#include "names/game.h"

typedef struct {
    u8 unknown0[0xD];
    u8 allowed[10];
    u8 unknown17[0x21];
} Definition;

extern const Definition *func_00549AE8(s32);

/* Returns 1 if the alpha mod's definition lists the weapon among the ten it can be fitted to. */
s32 alpha_mod_allows_weapon(s32 weapon, s32 mod)
{
    Definition definition;
    s32 i;

    definition = *func_00549AE8(mod);
    for (i = 0; i < 10; i++) {
        if (definition.allowed[i] == weapon) {
            return 1;
        }
    }
    return 0;
}
