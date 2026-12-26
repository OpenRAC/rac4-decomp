/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Hero Hero;
struct Hero {
    char _p0[0x2318];
    s32 current_weapon;
};

/* Returns the hero's current weapon (+0x2318), or -1 when it is weapon 1 or 0xD. */
s32 hero_get_moddable_weapon(Hero *hero) {
    s32 weapon;
    s32 result;

    weapon = hero->current_weapon;
    result = -1;
    if (weapon != 1) {
        result = ((weapon ^ 0xD) != 0) ? weapon : -1;
    }
    return result;
}
