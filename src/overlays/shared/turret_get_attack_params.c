#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 turret_get_attack_type(void *);
extern char turret_attack_type_1_params[];
extern char turret_attack_default_params[];
extern char turret_attack_type_5_params[];
extern char turret_attack_moby_type_3_params[];

/* Returns the parameter block for the attack: one for moby byte +0x67 equal to 3, else one for
   attack type 1, one for type 5 and a default for the rest. */
char *turret_get_attack_params(u8 *moby) {
    if (moby[0x67] == 3) {
        return turret_attack_moby_type_3_params;
    }
    switch (turret_get_attack_type(moby)) {
    case 1: return turret_attack_type_1_params;
    case 5: return turret_attack_type_5_params;
    case 0:
    case 2:
    case 3:
    case 4:
    default: return turret_attack_default_params;
    }
}
