#include "common.h"
#include "names/levels.h"

typedef struct DroneMoby DroneMoby;
typedef struct DroneVars DroneVars;
struct DroneVars {
    char _p0[0x3C0];
    s32 squad;
};
struct DroneMoby {
    char _p0[0xAC];
    DroneVars *vars;
};

s32 drone_reset(void *);
s32 drone_play_spawn_effect(void *);
s32 drone_is_destroyed(void *);


/* When the drone has a squad pointer (pvars +0x3C0) and is destroyed, starts it again and runs
   the follow-up call on it. */
void drone_respawn_if_destroyed(DroneMoby *moby) {
    if ((moby->vars->squad != 0) && (drone_is_destroyed(moby) != 0)) {
        drone_reset(moby);
        drone_play_spawn_effect(moby);
    }
}
