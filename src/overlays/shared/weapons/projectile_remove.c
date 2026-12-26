/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct ProjectileMoby ProjectileMoby;
typedef struct ProjectileVars ProjectileVars;
struct ProjectileVars {
    char _p0[0xA0];
    s32 fA0;
};
struct ProjectileMoby {
    char _p0[0xAC];
    ProjectileVars *vars;
};

s32 func_L00_005DD4A0(void *);
s32 func_L00_0067C350(s32);

/* Passes the word at +0xA0 of the moby's pvars (the slot its ground follower uses) to
   func_L00_0067C350, probably to free it, then calls func_L00_005DD4A0 on the moby. Used when a
   shot bursts or leaves the level. */
void projectile_remove(ProjectileMoby *moby) {
    func_L00_0067C350(moby->vars->fA0);
    func_L00_005DD4A0(moby);
}
