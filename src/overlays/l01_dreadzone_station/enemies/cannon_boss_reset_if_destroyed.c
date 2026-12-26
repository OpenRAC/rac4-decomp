#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct CannonBossVars CannonBossVars;
struct CannonBossVars {
    char _p0[0x410];
    s32 f410;
};
struct Moby {
    char _p0[0xAC];
    CannonBossVars *pvars;
};

s32 func_L01_004E35D0(void *);
s32 cannon_boss_is_destroyed(void *);


/* When the pvars word at +0x410 is set and the boss is destroyed, sets it up again. */
void cannon_boss_reset_if_destroyed(Moby *moby) {
    if ((moby->pvars->f410 != 0) && (cannon_boss_is_destroyed(moby) != 0)) {
        func_L01_004E35D0(moby);
    }
}
