#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct ShieldBossVars ShieldBossVars;
struct ShieldBossVars {
    char _p0[0x410];
    s32 f410;
};
struct Moby {
    char _p0[0xAC];
    ShieldBossVars *pvars;
};

s32 shield_boss_revive(void *);
s32 shield_boss_is_dead(void *);


/* Runs the boss's removal when its flag at +0x410 is set and `shield_boss_is_dead` says so. */
void shield_boss_revive_if_dead(Moby *moby) {
    if ((moby->pvars->f410 != 0) && (shield_boss_is_dead(moby) != 0)) {
        shield_boss_revive(moby);
    }
}
