#include "common.h"
#include "names/levels.h"

/* Returns 1 for surface types 1 and 3, which are treated as burning ground. */
s32 surface_is_burning(s32 surface) {
    if ((surface == 1) || (surface == 3)) {
        return 1;
    }
    return 0;
}
