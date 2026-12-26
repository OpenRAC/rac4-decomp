#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct LinkBeamVars LinkBeamVars;
struct LinkBeamVars {
    char _p0[0x88];
    s32 attachment;
};
struct Moby {
    char _p0[0xAC];
    LinkBeamVars *vars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns whether the beam has an attachment. */
s32 link_beam_is_attached(Moby *moby) {
    return moby->vars->attachment != 0;
}
