#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
typedef struct Type3 Type3;
struct Type3 {
    char _p0[0x2B8];
    s32 driver;
};
struct Type2 {
    char _p0[0x2E0];
    Type3 *vehicle;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the driver of the walker. */
s32 walker_get_driver(Type1 *moby) {
    return moby->vars->vehicle->driver;
}
