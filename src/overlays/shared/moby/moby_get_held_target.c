#include "common.h"
#include "names/levels.h"

typedef struct MobyView MobyView;
typedef struct HolderVars HolderVars;
struct HolderVars {
    char _p0[0x9C];
    s32 target;
};
struct MobyView {
    char _p0[0xAC];
    HolderVars *vars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the target the moby holds (pvar+0x9C). */
s32 moby_get_held_target(MobyView *moby) {
    return moby->vars->target;
}
