#include "common.h"

/* Returns the first word of the object, or 0 for null. */
s32 func_01EDB058(s32 *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (arg0 != NULL) {
        var_v0 = *arg0;
    }
    return var_v0;
}
