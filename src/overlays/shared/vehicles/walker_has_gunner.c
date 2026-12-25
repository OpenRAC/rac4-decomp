#include "common.h"
#include "names/levels.h"

/* Returns true when the walker has a gunner. */
s32 walker_has_gunner(char *moby,char *vars) {
    return *(s32 *)(*(char **)(vars+736)+700)!=0;
}
