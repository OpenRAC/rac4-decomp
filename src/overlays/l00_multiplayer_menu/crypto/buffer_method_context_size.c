#include "common.h"
#include "names/levels.h"

/* Method that stores 8 in its argument and returns 0. */
s32 buffer_method_context_size(s32 *size_out) {
    *size_out = 8;
    return 0;
}
