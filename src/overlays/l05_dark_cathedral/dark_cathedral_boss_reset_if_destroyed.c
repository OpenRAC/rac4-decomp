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

s32 boss_moby_reset(void *);
s32 dark_cathedral_boss_is_in_death_state(void *);


/* Sets the boss up again with `boss_moby_reset` when the word at +0x430 of its private data is
   set and it is in its destroyed state. */
void dark_cathedral_boss_reset_if_destroyed(Moby *moby) {
    if ((moby->vars->f410 != 0) && (dark_cathedral_boss_is_in_death_state(moby) != 0)) {
        boss_moby_reset(moby);
    }
}
