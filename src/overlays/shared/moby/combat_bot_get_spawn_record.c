#include "common.h"
#include "names/levels.h"

typedef struct MobyView MobyView;
struct MobyView {
    char _p0[0xAC];
    s32 pvars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address of the block at pvars +0x438. */
s32 combat_bot_get_spawn_record(MobyView *moby) {
    return moby->pvars + 0x438;
}
