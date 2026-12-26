#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct DarkCathedralBossVars DarkCathedralBossVars;
struct DarkCathedralBossVars {
    char _p0[0x430];
    s32 f410;
};
struct Moby {
    char _p0[0xAC];
    DarkCathedralBossVars *vars;
};

s32 func_L01_004E35D0(void *);
s32 func_L05_004DB948(void *);


/* Sets the boss up again with func_L01_004E35D0 when the word at +0x430 of its private data is
   set and it is in its destroyed state. */
void dark_cathedral_boss_reset_if_destroyed(Moby *moby) {
    if ((moby->vars->f410 != 0) && (func_L05_004DB948(moby) != 0)) {
        func_L01_004E35D0(moby);
    }
}
