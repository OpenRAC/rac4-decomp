#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xAC];
    s32 pvars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the spawn record of the jumping bot, at vars+0x438. */
s32 jumping_bot_get_spawn_record(Type1 *moby) {
    return moby->pvars + 0x438;
}
