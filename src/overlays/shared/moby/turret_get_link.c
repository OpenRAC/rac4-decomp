#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x278];
    s32 linked_moby;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *pvars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the word at +0x278 of the moby's vars, the object the turret keeps linked to itself. */
s32 turret_get_link(Type1 *moby) {
    return moby->pvars->linked_moby;
}
