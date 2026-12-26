#include "common.h"
#include "names/levels.h"

typedef struct FlyingEnemyRespawnMoby FlyingEnemyRespawnMoby;
typedef struct FlyingEnemyRespawnVars FlyingEnemyRespawnVars;
struct FlyingEnemyRespawnVars {
    char _p0[0x3C0];
    s32 encounter;
};
struct FlyingEnemyRespawnMoby {
    char _p0[0xAC];
    FlyingEnemyRespawnVars *vars;
};

s32 flying_enemy_respawn(void *);
void func_L01_004ADF78(void *);
s32 flying_enemy_is_destroyed(void *);


/* Once the moby is destroyed and vars member 0x3C0 is set, runs `flying_enemy_respawn` and
   func_L01_004ADF78 on it. */
void flying_enemy_respawn_if_destroyed(FlyingEnemyRespawnMoby *moby) {
    if ((moby->vars->encounter != 0) && (flying_enemy_is_destroyed(moby) != 0)) {
        flying_enemy_respawn(moby);
        func_L01_004ADF78(moby);
    }
}
