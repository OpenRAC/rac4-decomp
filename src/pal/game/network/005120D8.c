#include "common.h"

#include "pal/profile_001721E0.h"

/* Returns 1 when id is in the online session state's list of ids. */
s32 func_005120D8(s32 id) {
    s32 i;

    for (i = 0; i < D_001721E0.f1C; i++) {
        if ((&D_001721E0.f228)[i] == id) {
            return 1;
        }
    }
    return 0;
}
