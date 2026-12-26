#include "common.h"
#include "names/levels.h"

typedef struct TrooperResetMoby TrooperResetMoby;
typedef struct TrooperResetVars TrooperResetVars;
struct TrooperResetVars {
    char _p0[0x410];
    s32 f410;
};
struct TrooperResetMoby {
    char _p0[0xAC];
    TrooperResetVars *vars;
};

s32 route_trooper_reset(void *);
void route_trooper_spawn_bone_effect(void *);
s32 route_trooper_is_destroyed(void *);


/* When vars member 0x410 is set and the trooper is destroyed, resets it and runs
   `route_trooper_spawn_bone_effect`. */
void route_trooper_reset_if_destroyed(TrooperResetMoby *moby) {
    if ((moby->vars->f410 != 0) && (route_trooper_is_destroyed(moby) != 0)) {
        route_trooper_reset(moby);
        route_trooper_spawn_bone_effect(moby);
    }
}
