#include "common.h"
#include "names/levels.h"

typedef struct PathShipMoby PathShipMoby;
typedef struct PathShipVars PathShipVars;
struct PathShipVars {
    char _p0[0x440];
    s32 target;
};
struct PathShipMoby {
    char _p0[0xAC];
    PathShipVars *vars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the word at +0x440 of the moby's pvars, which the path ship uses as the moby it is
   after. */
s32 path_ship_get_target_l10(PathShipMoby *moby) {
    return moby->vars->target;
}
