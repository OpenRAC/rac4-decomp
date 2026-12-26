#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct StationBossVars StationBossVars;
struct StationBossVars {
    char _p0[0x410];
    s32 f410;
};
struct Moby {
    char _p0[0xAC];
    StationBossVars *pvars;
};

s32 station_boss_revive(void *);
s32 station_boss_is_dead(void *);


/* Runs the station boss's removal when its flag at +0x410 is set and `station_boss_is_dead` says so. */
void station_boss_revive_if_dead(Moby *moby) {
    if ((moby->pvars->f410 != 0) && (station_boss_is_dead(moby) != 0)) {
        station_boss_revive(moby);
    }
}
