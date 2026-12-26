#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xAC];
    s32 pvars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the spawn record of the exploder, 0x440 bytes into the moby's pvars. */
s32 exploder_get_spawn_record(Type1 *moby) {
    return moby->pvars + 0x440;
}
